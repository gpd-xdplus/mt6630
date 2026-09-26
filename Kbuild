# MT6630 connectivity (WMT/STP core + wlan gen3) as out-of-tree modules for
# the mainline 6.12 kernel. Ported from the vendor 3.18 tree.
obj-m += common/ wlan/

# Logging macros embed __FILE__: keep the build machine's paths out of the modules.
subdir-ccflags-y += -ffile-prefix-map=$(realpath $(src))/=mt6630/
