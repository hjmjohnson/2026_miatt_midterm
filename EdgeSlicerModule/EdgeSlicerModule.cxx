
// inclusion of utilized header files
#include "itkImage.h"
#include "itkImageFileReader.h"
#include "itkImageFileWriter.h"
#include "EdgeSlicerModuleCLP.h"

#include "itkLaplacianRecursiveGaussianImageFilter.h" // XXX TODO: THIS MAY BE WRONG OR CORRECT, Add a comment defending your final choice for this line

/*XXXX*/ //TODO:  Add extra resources here


template <class EdgeFilterType>
typename EdgeFilterType::OutputImageType::Pointer
DoEdgeFiltering(typename EdgeFilterType::InputImageType::Pointer inputImage)
{
  typename EdgeFilterType::OutputImageType::Pointer OutputImage;
    {
      typename EdgeFilterType::Pointer edgeFilter = XXXX;
    XXXX ;
    ....
    XXXX ;
    XXXX ;
    OutputImage = edgeFilter->GetOutput();
    }
  //NOTE: edgeFilter object no longer exists here, and can not be part of a pipeline
  //at this point.


  //DEBUG: TODO: Remove this debug output in your final answer
  std::cout << OutputImage  << std::endl;
  //DEBUG: Does the output image have reasonable values here?
  return OutputImage;

}

int main(int argc, char* * argv)
{
  PARSE_ARGS;

  // Definition of input/output pixel types and Dimension variable
  constexpr size_t Dimension = 6000;  // XXX TODO: THIS MAY BE WRONG OR CORRECT, Add a comment defending your final choice for this line <--- Fix it
  using InputPixelType = unsigned long long;  // XXX TODO: THIS MAY BE WRONG OR CORRECT, Add a comment defending your final choice for this line
  using OutputPixelType = unsigned long long; // XXX TODO: THIS MAY BE WRONG OR CORRECT, Add a comment defending your final choice for this line

  using InputImageType = itk::Image<InputPixelType, Dimension>;   // Defining Input/Output Image types
  using ReaderType = itk::ImageFileReader<InputImageType>;  // Defining Reader/Writer
  ReaderType::Pointer reader = ReaderType::New();   // Creating a new instance of the Reader/Writer
  reader->SetFileName( inputVolume.c_str() );     // XXX TODO: THIS MAY BE WRONG OR CORRECT, Add a comment defending your final choice for this line (where is inputVolume declared?)

  reader->Update();


  using OutputImageType = itk::Image<OutputPixelType, Dimension>;
  OutputImageType::Pointer myEdgeImage;
  if(filterKind == "LoG")
    {
    std::cout << "Running LoG" << std::endl;
    // See hints from: (LoG) - LaplacianRecursiveGaussian:    https://itk.org/ITKExamples/src/Filtering/ImageFeature/LaplacianRecursiveGaussianImageFilter/Documentation.html?highlight=laplacian
    using LoGFilterType = XXXX ;
    myEdgeImage = DoEdgeFiltering<LoGFilterType>( reader->GetOutput() );
    }
  /*  HINT:  Get the first one to work first before attempting others.
  else if (filterKind == "Sobel")
    {
    // (Sobel) - Sobel:  https://itk.org/ITKExamples/src/Filtering/ImageFeature/SobelEdgeDetectionImageFilter/Documentation.html?highlight=sobel
    std::cout << "Running Sobel" << std::endl;
    XXXX
    }
  else if (filterKind == "GM")
    {
    std::cout << "Running GM" << std::endl;
    //(GM) - GradientMagnitudeRecursiveGaussian:     https://itk.org/ITKExamples/src/Filtering/ImageGradient/ComputeGradientMagnitudeRecursiveGaussian/Documentation.html?highlight=gradientmagnitudeimagefilter
    XXXX
    }
    */
  else
    {
    std::cout << "INVALID filterKind provided" << std::endl;
    return EXIT_FAILURE;
    }

  using WriterType = itk::ImageFileWriter<OutputImageType>; // XXX TODO: THIS MAY BE WRONG OR CORRECT, Add a comment defending your final choice for this line
  WriterType::Pointer writer = WriterType::New();
  writer->SetInput(myEdgeImage);
  writer->SetFileName( outputVolume.c_str() );
  try
    {
    writer->Update();
    }
  catch( itk::ExceptionObject & err )
    {
    std::cerr << "Unsupported File Format ... " << std::endl;
    std::cerr << err << std::endl;
    return EXIT_FAILURE;
    }

  return EXIT_SUCCESS;
}
