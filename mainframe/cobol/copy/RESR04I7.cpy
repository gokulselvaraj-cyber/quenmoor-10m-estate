      * ==================================================================
      * COPYBOOK : RESR04I7 - LEVANT REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR04I7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(16).
           05  RESR-LINE-COUNT            PIC S9(9) COMP.
           05  RESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESR-QUANTITY              PIC S9(9) COMP.
           05  RESR-CREATED-BY            PIC X(12).
           05  RESR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESR-PORT-OF-DISCHARGE     PIC X(5).
           05  RESR-TREATY-REF            PIC X(12).
           05  RESR-FILLER          PIC X(23).
