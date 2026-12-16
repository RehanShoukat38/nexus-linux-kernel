import tkinter as tk
from tkinter import ttk
from pathlib import Path
import platform
root=tk.Tk();root.title('ZENOVIX | Group 5 Control Center');root.geometry('1000x650');root.configure(bg='#101a2b')
tk.Label(root,text='ZENOVIX  /  CONTROL CENTER',font=('Sans',24,'bold'),bg='#101a2b',fg='#75e6da').pack(pady=15)
tk.Label(root,text=platform.release()+'  |  Group 5  |  RR 100 ms  |  Buffer 2 KB',bg='#101a2b',fg='white').pack()
nb=ttk.Notebook(root);nb.pack(fill='both',expand=True,padx=20,pady=20)
views=[]
for name,path in [('Scheduler','/proc/schedinfo_g5'),('Memory','/proc/memstat_g5'),('Device','/proc/group5_stats'),('System RAM','/proc/meminfo')]:
 frame=ttk.Frame(nb);nb.add(frame,text=name);t=tk.Text(frame,bg='#17263b',fg='#dceeff',font=('Monospace',11));t.pack(fill='both',expand=True);views.append((t,path))
def refresh():
 for t,p in views:
  try: s=Path(p).read_text()
  except OSError as e: s=str(e)+'\nMemory details require privileged access. Use sudo cat in terminal.'
  t.configure(state='normal');t.delete('1.0','end');t.insert('1.0',s);t.configure(state='disabled')
 root.after(3000,refresh)
refresh();root.mainloop()
