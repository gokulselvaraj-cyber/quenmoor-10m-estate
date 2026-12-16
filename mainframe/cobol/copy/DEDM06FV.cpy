      * ==================================================================
      * COPYBOOK : DEDM06FV - AMER1MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM06FV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(10).
           05  DEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDM-CREATED-BY            PIC X(12).
           05  DEDM-LIEN-FLAG             PIC X.
           05  DEDM-EXPIRY-DATE           PIC 9(8).
           05  DEDM-EXPIRY-DATE-R REDEFINES DEDM-EXPIRY-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-CONTACT-EMAIL         PIC X(80).
           05  DEDM-PORT-OF-LOADING       PIC X(5).
           05  DEDM-CURRENCY-CODE         PIC X(3).
           05  DEDM-INSURED-NAME          PIC X(60).
           05  DEDM-FILLER          PIC X(35).
