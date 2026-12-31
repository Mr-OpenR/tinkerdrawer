// Prints the words in a picture. swift scripts/ocr.swift window.png
import AppKit
import Vision

guard let image = NSImage(contentsOfFile: CommandLine.arguments[1])?.cgImage(forProposedRect: nil, context: nil, hints: nil) else { exit(1) }
let request = VNRecognizeTextRequest()
try VNImageRequestHandler(cgImage: image).perform([request])
for found in request.results ?? [] { print(found.topCandidates(1).first?.string ?? "") }
