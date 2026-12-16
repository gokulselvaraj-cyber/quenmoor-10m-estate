      * ==================================================================
      * COPYBOOK : EXPM031L - IBERIA MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM031L.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(16).
           05  EXPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPM-TREATY-REF            PIC X(12).
           05  EXPM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPM-VOYAGE-REF            PIC X(16).
           05  EXPM-STATUS-CODE           PIC X(3).
           05  EXPM-CANCELLED-FLAG        PIC X.
           05  EXPM-PERIL-CODE            PIC X(4).
           05  EXPM-FILLER          PIC X(25).
