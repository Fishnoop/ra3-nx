import re
for R in ['/root/w/rexglue-sdk-nx']:
    def sub(p,a,b,n=1):
        s=open(R+'/'+p).read(); assert s.count(a)>=1,(p,a); s=s.replace(a,b,n); open(R+'/'+p,'w').write(s)
    C='src/graphics/vulkan/deferred_command_buffer.cpp'
    P='src/graphics/vulkan/command_processor.cpp'
    for f,anchor,kind in [
      ('src/graphics/vulkan/render_target_cache.cpp','          command_processor_.SubmitBarriers(true);\n#if REX_PLATFORM_SWITCH\n          if (!RexSwitchPerfSkip(4))\n#endif\n          command_buffer.CmdVkDispatch(copy_group_count_x','kGpuSectionResolveCopy, pitch_MARK'),
      ('src/graphics/vulkan/render_target_cache.cpp','      command_processor_.SubmitBarriers(true);\n#if REX_PLATFORM_SWITCH\n      if (!RexSwitchPerfSkip(4))\n#endif\n      command_buffer.CmdVkDispatch(\n','kGpuSectionEdramDump'),
      ('src/graphics/vulkan/texture_cache.cpp','      command_processor_.SubmitBarriers(true);\n#if REX_PLATFORM_SWITCH\n      if (!RexSwitchPerfSkip(8))\n#endif\n      command_buffer.CmdVkDispatch(group_count_x, group_count_y, load_constants.size','kGpuSectionTextureLoad')]:
        import os
        anchor=anchor if anchor in open(R+'/'+f).read() else anchor.split('\n')[0]+'\n'+anchor.split('\n')[-2 if anchor.endswith('\n') else -1]+('\n' if anchor.endswith('\n') else '')
        sub(f,anchor,'      command_buffer.CmdMarkGpuSection(DeferredCommandBuffer::'+kind.replace(', pitch_MARK','')+');\n'+anchor)
    sub('src/graphics/vulkan/shared_memory.cpp','  upload_regions_.clear();\n  VkBuffer upload_buffer_previous','  command_buffer.CmdMarkGpuSection(DeferredCommandBuffer::kGpuSectionUpload);\n  upload_regions_.clear();\n  VkBuffer upload_buffer_previous')
    s=open(R+'/'+C).read()
    i=s.index('    stream_remaining -= header.arguments_size_elements;\n  }\n'); j=i+len('    stream_remaining -= header.arguments_size_elements;\n  }\n')
    s=s[:j]+'  gpu_section_timer.End(command_buffer);\n'+s[j:]; open(R+'/'+C,'w').write(s)
    s=open(R+'/src/graphics/vulkan/render_target_cache.cpp').read()
    i=s.index('bool VulkanRenderTargetCache::ClearWithoutTransfers('); i=s.index('{\n',i)+2
    s=s[:i]+'  command_processor_.deferred_command_buffer().CmdMarkGpuSection(DeferredCommandBuffer::kGpuSectionClear);\n'+s[i:]; open(R+'/src/graphics/vulkan/render_target_cache.cpp','w').write(s)
    s=open(R+'/'+P).read()
    i=s.index('void VulkanCommandProcessor::IssueSwap('); k=s.index('BeginSubmission(true)',i); 
