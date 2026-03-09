# To compile the code
make

# To run the code

To use as heuristic: --instance .. --mcnfp 1 [keep as is] --model [1=Preferences, 2=Contact Min, 3=Contact Max] .. --heur [0 for exact, 1 for heuristic]
To use as validator: --instance .. --solution .. --model [1=Preferences, 2=Contact Min, 3=Contact Max] --validator 1


./scheduler --instance ./RunFiles/LargerInput_ITC10.csv --mcnfp 1 --model 3 --heur 0 --solution LargerInput_ITC10_MCNFPNew_SoMax_Sol.csv

