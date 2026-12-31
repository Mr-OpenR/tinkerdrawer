// Copies text so that it stays on this Mac and out of clipboard managers.
#import <AppKit/AppKit.h>
#include <stdint.h>

uint32_t tinker_copy_secret(const uint8_t *text, size_t len) {
    @autoreleasepool {
        NSString *string = [[NSString alloc] initWithBytes:text length:len encoding:NSUTF8StringEncoding];
        if (!string) return 0;
        NSPasteboard *board = NSPasteboard.generalPasteboard;
        [board prepareForNewContentsWithOptions:NSPasteboardContentsCurrentHostOnly];
        return [board setString:@"" forType:@"org.nspasteboard.ConcealedType"] && [board setString:string forType:NSPasteboardTypeString];
    }
}
