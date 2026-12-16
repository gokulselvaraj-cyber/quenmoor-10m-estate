      * ==================================================================
      * COPYBOOK : DEDH01Y7 - AMER HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH01Y7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(16).
           05  DEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDH-PRIORITY              PIC S9(9) COMP.
           05  DEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDH-CREATED-BY            PIC X(12).
           05  DEDH-CANCELLED-FLAG        PIC X.
           05  DEDH-CONTACT-EMAIL         PIC X(80).
           05  DEDH-EFFECTIVE-DATE        PIC 9(8).
           05  DEDH-EFFECTIVE-DATE-R REDEFINES DEDH-EFFECTIVE-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-CREATED-TS            PIC X(26).
           05  DEDH-TREATY-REF            PIC X(12).
           05  DEDH-FILLER          PIC X(23).
