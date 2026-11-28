/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Simple Math Game
  ******************************************************************************
  * @attention
  *
  * This game presents the user with a math question. It is played over the serial interface.
  * The user can reset the game with the on-board reset button of the NUCLEO board.
  * Baud Rate = 115200
  *
  * Copyright (c) 2023 STMicroelectronics.
  * Copyright (c) 2023 Dr. Billy Kihei, for CPE 2200
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_DMA_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t titleMessage[] =
	    "\r\n"
	    "Celestial Sentinel: Saint Michael's Shield\r\n"
		 "========================================\r\n"
		    "       CELESTIAL SENTINEL\r\n"
		    "     Saint Michael's Shield\r\n"
		    "========================================\r\n"
		    "1. Start Game\r\n"
		    "2. Continue Game\r\n"
		    "3. Quit\r\n"
		    "\r\n"
		    "Choose an option: ";
uint8_t menuChoice = 0;
enum GameState
{
	MainMenu,
	CharacterMenu,
	DifficultyMenu,
	Explore,
	VillageSquare,
	Churchyard,
	FirstPuzzle,
	GameOver,
	SecondPuzzle,
	ThirdPuzzle,
	QuitGame,
	Win,
	Inventory
};
enum GameState resumeState = Explore;
enum GameState gameState = MainMenu;
enum GameState inventoryReturnState = Explore;

uint8_t characterMenuShown = 0;
uint8_t difficultyMenuShown = 0;
uint8_t puzzleAttemptLimit = 0;
uint8_t exploreMenuShown = 0;
uint8_t hasCross = 0;
uint8_t villageSquareShown = 0;
uint8_t gameOverShown = 0;
uint8_t churchyardShown = 0;
uint8_t battleChoice = 0;
uint8_t puzzleAttemptsRemaining = 0;
uint8_t firstPuzzleShown = 0;
uint8_t secondPuzzleShown = 0;
uint8_t thirdPuzzleShown = 0;
uint8_t winShown = 0;
uint8_t quitShown = 0;
uint8_t mainMenuShown = 0;
uint8_t canContinue = 0;
uint8_t inventoryShown = 0;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_DMA_Init();
  /* USER CODE BEGIN 2 */
/* USER CODE END 2 */

  while (1)
  {
	  if(gameState == MainMenu)
	  {
		  if(mainMenuShown == 0){
			  HAL_UART_Transmit(&huart2, titleMessage, sizeof(titleMessage)-1, 100);
			  mainMenuShown = 1;
		  }
		  if(HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK)
		  {
			  switch(menuChoice)
			  {
			  case '1':
				  //reset the progress of the game
				  hasCross = 0;
				  battleChoice = 0;
				  puzzleAttemptLimit = 0;
				  puzzleAttemptsRemaining = 0;
				  canContinue =0;
				  resumeState = Explore;
				  mainMenuShown = 0;
				  characterMenuShown =0;
				  difficultyMenuShown = 0;
				  exploreMenuShown = 0;
				  villageSquareShown = 0;
				  churchyardShown = 0;
				  firstPuzzleShown = 0;
				  secondPuzzleShown = 0;
				  thirdPuzzleShown = 0;
				  gameOverShown = 0;
				  winShown = 0;
				  quitShown = 0;

				  gameState = CharacterMenu;
				  break;
			  case '2':
				  if(canContinue ==1){
					  exploreMenuShown =0;
					  villageSquareShown = 0;
					  gameState = resumeState;
				  }else{
					  uint8_t cantContinueMessage[] =
					            "\r\nNo paused game is available.\r\n"
					            "Choose 1 to start a new game: ";
					  HAL_UART_Transmit(&huart2, cantContinueMessage, sizeof(cantContinueMessage)-1,100);
				  }break;
			  case '3':
				  gameState = QuitGame;
				  break;
			  default:
				  break;
			  }
		  }
	  }else if(gameState == CharacterMenu)
	  {
		  if(characterMenuShown == 0)
		  {
			  uint8_t characterMessage[]=
			            "\r\n"
			            "CHARACTER SELECTION\r\n"
			            "Saint Michael the Archangel\r\n"
			            "Protector of the vulnerable.\r\n"
			            "\r\n"
			            "1. Select Saint Michael\r\n"
			            "Choose an option: ";

			  HAL_UART_Transmit(&huart2, characterMessage, sizeof(characterMessage)-1,100);
			  characterMenuShown = 1;
		  }
		  if (HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK)
		  {
			  if(menuChoice == '1')
			  {
				  uint8_t equipmentMessage[]=
					        "\r\n"
					        "SAINT MICHAEL'S EQUIPMENT\r\n"
					        "\r\n"
					        "ARCHANGEL SWORD\r\n"
					        "        /\\\r\n"
					        "        ||\r\n"
					        "        ||\r\n"
					        "        ||\r\n"
					        "     ===++===\r\n"
					        "        ||\r\n"
					        "        ()\r\n"
					        "\r\n"
					        "SAINT MICHAEL'S SHIELD\r\n"
					        "      .-------.\r\n"
					        "      |   +   |\r\n"
					        "      | --+-- |\r\n"
					        "      |   +   |\r\n"
					        "       \\     /\r\n"
					        "        \\   /\r\n"
				            "         \\_/\r\n"
					        "\r\n"
					        "You carry your sword and shield into Oakheaven.\r\n";
				  HAL_UART_Transmit(&huart2, equipmentMessage, sizeof(equipmentMessage)-1, 100);
				  gameState = DifficultyMenu;
			  }
		  }
	  }else if (gameState == DifficultyMenu)
	  {
		  if(difficultyMenuShown == 0)
		  {
			  uint8_t difficultyMessage[] =
			            "\r\n"
			            "SELECT DIFFICULTY\r\n"
			            "1. Easy - 3 attempts per puzzle\r\n"
			            "2. Hard - 1 attempt per puzzle\r\n"
			            "Choose an option: ";
			  HAL_UART_Transmit(&huart2, difficultyMessage, sizeof(difficultyMessage) - 1, 100);

			  difficultyMenuShown = 1;
		  }
		  if (HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
			  switch (menuChoice){
			  case '1':
				  puzzleAttemptLimit = 3;
				  gameState = Explore;
				  break;
			  case '2':
				  puzzleAttemptLimit = 1;
				  gameState = Explore;
				  break;
			  default:
				  break;
			  }
		  }
	  }else if (gameState == Explore)
	  {
		  if (exploreMenuShown == 0)
		  {
			  uint8_t  exploreMessage[] =
					  "\r\n"
					  "OAKHEAVEN - VILLAGE OUTSKIRTS\r\n"
					  "\r\n"
					  "You manifest as a humble traveler in Oakheaven,\r\n"
					  "a village suffering from plague.\r\n"
					  "Unseen demonic forces tempt the faithful into despair.\r\n"
					  "\r\n"
					  "You stand before a weathered stone cross at the\r\n"
					  "crossroads, covered in snow and neglected.\r\n"
					  "A small, carved wooden cross lies in the dirt.\r\n"
			            "\r\n"
			            "+-----------------------+\r\n"
			            "| @   +      Road east >|\r\n"
			            "+-----------------------+\r\n"
			            "@ = You   + = Wooden cross\r\n"
			            "\r\n"
			            "1. Take the wooden cross\r\n"
			            "2. Leave it and enter the village square\r\n"
					    "m. Return to main menu\r\n"
					    "i. Open inventory\r\n"
			            "Choose an option: ";

			  HAL_UART_Transmit(&huart2, exploreMessage, sizeof(exploreMessage) - 1, 100);
			  exploreMenuShown = 1;
		  }
		  if (HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
			  switch(menuChoice){
			  case '1':
			  {
				  uint8_t crossMessage[]=
					        "\r\n"
					        "       +---+\r\n"
					        "       |   |\r\n"
					        "   +---+   +---+\r\n"
					        "   |           |\r\n"
					        "   +---+   +---+\r\n"
					        "       |   |\r\n"
					        "       |   |\r\n"
					        "       +---+\r\n"
					        "CARVED WOODEN CROSS\r\n"
					        "You brush away the dirt and take the cross.\r\n"
					        "Added to your inventory.\r\n"
						   "You walk to the village square.\r\n";
				  HAL_UART_Transmit(&huart2, crossMessage, sizeof(crossMessage)-1, 100);
				  hasCross = 1;
				  gameState = VillageSquare;
				  break;
			  }

			  case '2':
			  {
				  uint8_t leaveCrossMessage[]=
					        "\r\n"
					        "You leave the carved wooden cross in the dirt.\r\n"
					        "It remains lost.\r\n"
					        "You walk to the village square.\r\n";
				  HAL_UART_Transmit(&huart2, leaveCrossMessage, sizeof(leaveCrossMessage)-1,100);
				  gameState = VillageSquare;
				  break;
			  }
			  case 'm':
				  resumeState = Explore;
				  canContinue = 1;
				  mainMenuShown = 0;
				  gameState = MainMenu;
				  break;
			  case 'i':
				  inventoryReturnState = Explore;
				  inventoryShown = 0;
				  gameState = Inventory;
				  break;

			  default:
				  break;
			  }
		  }
	  } else if (gameState== VillageSquare){
		  if(villageSquareShown == 0){
			  uint8_t villageMessage[] =
			            "\r\n"
			            "OAKHEAVEN - VILLAGE SQUARE\r\n"
			            "+---------------------------+\r\n"
			            "| Storehouse     Church road|\r\n"
			            "|     T               ^     |\r\n"
			            "|          @                |\r\n"
			            "+---------------------------+\r\n"
			            "@ = You   T = Thomas\r\n"
			            "\r\n"
			            "A demon whispers to Thomas the farmer.\r\n"
			            "Desperate with hunger, he reaches for\r\n"
			            "the storehouse door.\r\n"
			            "\r\n"
			            "1. Offer the wooden cross and pray\r\n"
			            "2. Physically block the storehouse door\r\n"
			            "3. Observe silently\r\n"
					    "m. Return to main menu\r\n"
					    "i. Open inventory\r\n"
			            "Choose an intervention: ";

			  HAL_UART_Transmit(&huart2, villageMessage, sizeof(villageMessage) - 1, 100);
			  villageSquareShown = 1;
		  } if (HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK)
		  {
			  if (menuChoice == '1'){
				  if(hasCross ==1){
					  uint8_t successMessage[]=
							    "\r\n"
							    "You place the wooden cross in Thomas's hands and pray.\r\n"
							    "Thomas the farmer is freed from temptation.\r\n"
							    "\r\n"
							    "He warns you that a massive shadow is blocking\r\n"
							    "the church doors so that none can pray.\r\n"
							    "You head to the churchyard.\r\n";
					  HAL_UART_Transmit(&huart2, successMessage, sizeof(successMessage) - 1, 100);
					  hasCross = 0;
					  gameState = Churchyard;
				  }else{
					  uint8_t missingItemMessage[]=
				                "\r\nYou do not have the wooden cross.\r\n"
				                "Choose another intervention: ";
					  HAL_UART_Transmit(&huart2, missingItemMessage, sizeof(missingItemMessage) - 1, 100);
				  }
			  }else if (menuChoice == '2'){
				  uint8_t blockMessage[]=
						    "\r\n"
						    "You physically block the storehouse door.\r\n"
						    "Thomas the farmer is terrified and flees.\r\n"
						    "The sin is stopped.\r\n"
						    "\r\n"
						    "You look up and see a shadow suffocating the\r\n"
						    "churchyard, keeping the villagers away.\r\n"
						    "You head to the churchyard.\r\n";
				  HAL_UART_Transmit(&huart2, blockMessage, sizeof(blockMessage) -1, 100);
				  gameState = Churchyard;
			  }else if (menuChoice == '3')
			  {
				  uint8_t observeMessage[]=
					        "\r\n"
					        "You observe silently, allowing the temptation\r\n"
					        "to run its course.\r\n"
					        "\r\n"
					        "Thomas the farmer yields completely to the demon.\r\n"
					        "He murders the magistrate for food.\r\n"
					        "\r\n"
					        "The village is lost to mortal sin.\r\n";
				  HAL_UART_Transmit(&huart2, observeMessage,sizeof(observeMessage)-1,100);
				  gameState = GameOver;
			  }else if(menuChoice == 'm'){
				  resumeState = VillageSquare;
				  canContinue = 1;
				  mainMenuShown = 0;
				  gameState = MainMenu;
			  }else if(menuChoice == 'i'){
				  inventoryReturnState = VillageSquare;
				  inventoryShown = 0;
				  gameState = Inventory;
			  }
		  }
	  }else if(gameState == GameOver){
		  if(gameOverShown == 0){
			  uint8_t gameOverMessage[]=
			            "\r\n"
			            "========================================\r\n"
			            "               GAME OVER\r\n"
			            "========================================\r\n"
			            "Your mission has failed.\r\n"
			            "Oakheaven remains in darkness.\r\n"
			            "\r\n"
			            "Press the board's RESET button to restart.\r\n";
			  HAL_UART_Transmit(&huart2, gameOverMessage, sizeof(gameOverMessage)-1, 100);
			  gameOverShown = 1;
		  }
	  }else if(gameState == Churchyard){
		  if(churchyardShown == 0){
			  uint8_t churchyardMessage[]=
			            "\r\n"
			            "OAKHEAVEN - CHURCHYARD\r\n"
			            "+---------------------------+\r\n"
			            "|       CHURCH DOORS        |\r\n"
			            "|            D              |\r\n"
			            "|   +    +       +    +     |\r\n"
			            "|            @              |\r\n"
			            "+---------------------------+\r\n"
			            "@ = You   D = Demon   + = Graves\r\n"
			            "\r\n"
					  "A Demon of Despair prowls the edge of the graveyard.\r\n"
					  "It blocks the church doors, starving the village\r\n"
					  "of grace and keeping the villagers from prayer.\r\n"
			            "\r\n"
			            "1. Draw your archangel sword\r\n"
			            "2. Command the demon in God's name\r\n"
			            "Choose an action: ";
			  HAL_UART_Transmit(&huart2, churchyardMessage, sizeof(churchyardMessage)- 1, 100);

			  churchyardShown = 1;
		  }
		  if(HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
			  if(menuChoice == '1' || menuChoice == '2'){
					  battleChoice = menuChoice;
					  puzzleAttemptsRemaining = puzzleAttemptLimit;
					  gameState = FirstPuzzle;
			  }
		  }
		  }else if (gameState == FirstPuzzle){
			  if(firstPuzzleShown == 0){
				  uint8_t firstPuzzleMessage[]=
				            "\r\n"
				            "THREE SEALS OF DESPAIR\r\n"
				            "Three seals protect the demon from your approach.\r\n"
				            "Break each seal to confront it.\r\n"
				            "\r\n"
				            "SEAL 1 - THE RIDDLE\r\n"
				            "An inscription glows upon the first seal:\r\n"
				            "\"I feed the hungry and forgive the fallen.\r\n"
				            "I offer kindness without demanding repayment.\r\n"
				            "What am I?\"\r\n"
				            "\r\n"
				            "1. Pride\r\n"
				            "2. Mercy\r\n"
				            "3. Fear\r\n"
				            "Choose your answer: ";

				  HAL_UART_Transmit(&huart2, firstPuzzleMessage, sizeof(firstPuzzleMessage) - 1, 100);
				  firstPuzzleShown = 1;

			  }if(HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
				  if(menuChoice == '2'){
					  uint8_t correctMessage[]=
					            "\r\nCorrect! Mercy breaks the first seal.\r\n";
					  HAL_UART_Transmit(&huart2, correctMessage,sizeof(correctMessage)-1, 100);
					  puzzleAttemptsRemaining = puzzleAttemptLimit;
					  gameState = SecondPuzzle;
				  }else if(menuChoice == '1' || menuChoice == '3'){
					  puzzleAttemptsRemaining--;
					  if(puzzleAttemptsRemaining == 0){
						  gameState = GameOver;
					  }else{
						  uint8_t incorrectMessage[]=
					                "\r\nIncorrect. You lose one attempt.\r\n"
					                "Choose again: ";

						  HAL_UART_Transmit(&huart2, incorrectMessage, sizeof(incorrectMessage) -1, 100);
					  }
				  }
			  }
		  }else if(gameState == SecondPuzzle){
			  if(secondPuzzleShown == 0){
				  uint8_t secondPuzzleMessage[] =
				            "\r\n"
				            "SEAL 2 - THE BELL LOCK\r\n"
				            "Numbers surround a lock shaped like a bell:\r\n"
				            "\r\n"
				            "    2    4    8    ?\r\n"
				            "\r\n"
				            "Each number is twice the one before it.\r\n"
				            "Choose the missing number to open the lock.\r\n"
				            "\r\n"
				            "1. 10\r\n"
				            "2. 12\r\n"
				            "3. 16\r\n"
				            "Choose your answer: ";

				  HAL_UART_Transmit(&huart2, secondPuzzleMessage, sizeof(secondPuzzleMessage) - 1, 100);
				  secondPuzzleShown = 1;
				  }if(HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
					  if(menuChoice == '3'){
						  uint8_t correctMessage[]=
						            "\r\nCorrect! The missing number is 16.\r\n"
						            "The bell rings and the second seal breaks.\r\n";

						  HAL_UART_Transmit(&huart2, correctMessage,sizeof(correctMessage)-1, 100);
						  puzzleAttemptsRemaining = puzzleAttemptLimit;
						  gameState = ThirdPuzzle;
					  }else if(menuChoice =='1' || menuChoice =='2'){
						  puzzleAttemptsRemaining--;
						  if(puzzleAttemptsRemaining ==0 ){
							  gameState = GameOver;
						  }else{
							  uint8_t incorrectMessage[]=
						                "\r\nIncorrect. You lose one attempt.\r\n"
						                "Choose again: ";

							  HAL_UART_Transmit(&huart2, incorrectMessage,sizeof(incorrectMessage)-1, 100);

						  }
					  }
			  }
		  }else if(gameState == ThirdPuzzle){
			  if(thirdPuzzleShown ==0){
				  uint8_t thirdPuzzleMessage[]=
				            "\r\n"
				            "SEAL 3 - THE FINAL GATE\r\n"
				            "Three doors stand before you.\r\n"
				            "Exactly ONE inscription is true.\r\n"
				            "\r\n"
				            "LEFT:   The safe path is behind this door.\r\n"
				            "MIDDLE: The safe path is not behind this door.\r\n"
				            "RIGHT:  The safe path is not behind the left door.\r\n"
				            "\r\n"
				            "Only one door leads safely to the demon.\r\n"
				            "Which door should you open?\r\n"
				            "\r\n"
				            "1. Left\r\n"
				            "2. Middle\r\n"
				            "3. Right\r\n"
				            "Choose your answer: ";
				  HAL_UART_Transmit(&huart2, thirdPuzzleMessage, sizeof(thirdPuzzleMessage)-1, 100);
				  thirdPuzzleShown = 1;
			  }if(HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
				  if(menuChoice == '2'){
					  uint8_t correctMessage[] =
					            "\r\nCorrect! Only the right inscription is true.\r\n"
					            "The middle door opens. The final seal breaks.\r\n";
					  HAL_UART_Transmit(&huart2, correctMessage, sizeof(correctMessage) - 1, 100);
					  gameState = Win;
				  }else if(menuChoice == '1' || menuChoice == '3'){
					  puzzleAttemptsRemaining--;
					  if(puzzleAttemptsRemaining == 0){
						  gameState = GameOver;
					  }else{
						  uint8_t incorrectMessage[]=
					                "\r\nIncorrect. You lose one attempt.\r\n"
					                "Choose again: ";
						  HAL_UART_Transmit(&huart2, incorrectMessage, sizeof(incorrectMessage)-1, 100);
					  }
				  }
			  }
		  }else if(gameState == Win)
		  {
			  if(winShown == 0)
			  {
				  if(battleChoice == '1'){
					  uint8_t swordEnding[] =
							    "\r\n"
							    "With the seals broken, you draw your archangel sword.\r\n"
							    "You clash with the demon in physical combat.\r\n"
							    "The Demon of Despair is slashed and cast back to hell.\r\n"
							    "\r\n"
							    "The demon is destroyed. Seeing the path clear,\r\n"
							    "the villagers rush into the church.\r\n"
							    "The village is saved.\r\n";
					  HAL_UART_Transmit(&huart2, swordEnding, sizeof(swordEnding)-1, 100);
				  }else{
					  uint8_t prayerEnding[]=
							    "\r\n"
							    "With the seals broken, you use your spiritual authority\r\n"
							    "and command the demon to depart in God's name.\r\n"
							    "The Demon of Despair cowers at the Holy Name\r\n"
							    "and vanishes. The shadow breaks effortlessly.\r\n"
							    "\r\n"
							    "The church doors open, and the villagers flood\r\n"
							    "inside to give thanks. The village is saved.\r\n";
					  HAL_UART_Transmit(&huart2, prayerEnding, sizeof(prayerEnding)-1, 100);
				  }
				  uint8_t winMessage[]=
				            "========================================\r\n"
				            "                VICTORY\r\n"
				            "          OAKHEAVEN IS SAVED\r\n"
				            "========================================\r\n"
				            "Your mission is complete.\r\n"
				            "\r\n"
				            "Press the board's RESET button to restart.\r\n";

				  HAL_UART_Transmit(&huart2, winMessage, sizeof(winMessage)-1, 100);
				  winShown = 1;
			  }
		  }else if (gameState == QuitGame){
			  if(quitShown == 0){
				  uint8_t quitMessage[]=
				            "\r\n"
				            "Your journey has ended.\r\n"
				            "Thank you for playing Celestial Sentinel.\r\n"
				            "\r\n"
				            "Press the board's RESET button to restart.\r\n";
				  HAL_UART_Transmit(&huart2,quitMessage,sizeof(quitMessage)-1, 100);

				  quitShown =1;
			  }
		  }else if (gameState == Inventory)
		  {
			  if(inventoryShown == 0){
				  uint8_t inventoryMessage[]=
				            "\r\n"
				            "========== INVENTORY ==========\r\n"
				            "- Archangel Sword\r\n"
				            "- Saint Michael's Shield\r\n";
				  HAL_UART_Transmit(&huart2, inventoryMessage, sizeof(inventoryMessage)-1, 100);
				  if(hasCross ==1){
					  uint8_t crossMessage[] =
							  "- Carved Wooden Cross\r\n";
					  HAL_UART_Transmit(&huart2, crossMessage, sizeof(crossMessage)-1, 100);
				  }
				  uint8_t closeMessage[]=
						  "\r\nb. Close inventory\r\n";
				  HAL_UART_Transmit(&huart2,closeMessage,sizeof(closeMessage)-1,100);
				  inventoryShown = 1;
			  }
			  if(HAL_UART_Receive(&huart2, &menuChoice, 1, 100) == HAL_OK){
				  if(menuChoice == 'b'){
					  exploreMenuShown = 0;
					  villageSquareShown = 0;
					  gameState = inventoryReturnState;
				  }
			  }
		  }
		  }
	  }

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel6_IRQn);
  /* DMA1_Channel7_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel7_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel7_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

