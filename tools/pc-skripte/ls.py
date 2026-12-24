import json,glob
d=json.load(open(glob.glob('/tmp/claude-tool-results/*/mcp-remote-devices-device_list_dir*')[0]))
e=d['entries'];print(len(e),d.get('truncated'))
for x in e:
  if x.get('depth',1)<=2: print(x)
print('---big/exe')
for x in sorted((x for x in e if x['type']=='file'),key=lambda x:-x.get('size',0))[:25]: print(x['size'],x['name'])
for x in e:
  if x['name'].lower().endswith(('.xex','.exe','.dll','.xexp')): print('X',x)
