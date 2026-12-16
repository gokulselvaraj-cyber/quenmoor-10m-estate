      * ==================================================================
      * COPYBOOK : EXPM01XL - AMER MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM01XL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(12).
           05  EXPM-CANCELLED-FLAG        PIC X.
           05  EXPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPM-EXPIRY-DATE           PIC 9(8).
           05  EXPM-EXPIRY-DATE-R REDEFINES EXPM-EXPIRY-DATE.
               10  EXPM-YYYY  PIC 9(4).
               10  EXPM-MM    PIC 99.
               10  EXPM-DD    PIC 99.
           05  EXPM-TREATY-REF            PIC X(12).
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPM-CURRENCY-CODE         PIC X(3).
           05  EXPM-FILLER          PIC X(25).
