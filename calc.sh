echo "Enter two numbers:"
read a
read b

while true; do
  echo "Choose operation:"
  echo "1. Addition"
  echo "2. Subtraction"
  echo "3. Multiplication"
  echo "4. Division"
  echo "5. Exit"
  read choice
  resultsum=$((a + b))
  resultsub=$((a - b))
  resultsmul=$((a * b))
   if [ $b -ne 0 ]; then
   	resultsdiv=$((a / b))
       else
         echo "Cannot divide by zero"
       fi;
  

  case $choice in
    1) echo "Sum: $resultsum";;
    2) echo "Difference: $resultsub";;
    3) echo "Product: $resultsmul";;
    4) echo "Division: $resultsdiv";;
    5) echo "Exit"; break;;
    *) echo "Invalid choice";;
  esac
done