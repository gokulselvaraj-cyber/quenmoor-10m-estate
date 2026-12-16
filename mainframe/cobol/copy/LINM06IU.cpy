      * ==================================================================
      * COPYBOOK : LINM06IU - AMER1MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM06IU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(12).
           05  LINM-EFFECTIVE-DATE        PIC 9(8).
           05  LINM-EFFECTIVE-DATE-R REDEFINES LINM-EFFECTIVE-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-CURRENCY-CODE         PIC X(3).
           05  LINM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINM-PRIORITY              PIC S9(9) COMP.
           05  LINM-EXPIRY-DATE           PIC 9(8).
           05  LINM-EXPIRY-DATE-R REDEFINES LINM-EXPIRY-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-APPROVED-FLAG         PIC X.
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-VOYAGE-REF            PIC X(16).
           05  LINM-CANCELLED-FLAG        PIC X.
           05  LINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-FILLER          PIC X(22).
