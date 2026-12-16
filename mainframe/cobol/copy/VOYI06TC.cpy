      * ==================================================================
      * COPYBOOK : VOYI06TC - NORDIC1INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI06TC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYI-LINE-COUNT            PIC S9(9) COMP.
           05  VOYI-CURRENCY-CODE         PIC X(3).
           05  VOYI-PORT-OF-LOADING       PIC X(5).
           05  VOYI-VOYAGE-REF            PIC X(16).
           05  VOYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYI-FILLER          PIC X(16).
