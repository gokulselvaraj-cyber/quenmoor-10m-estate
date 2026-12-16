      * ==================================================================
      * COPYBOOK : DEDH04Q7 - LEVANT HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH04Q7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(10).
           05  DEDH-APPROVED-FLAG         PIC X.
           05  DEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDH-CREATED-BY            PIC X(12).
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-STATUS-CODE           PIC X(3).
           05  DEDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDH-REMARKS               PIC X(120).
           05  DEDH-EXPIRY-DATE           PIC 9(8).
           05  DEDH-EXPIRY-DATE-R REDEFINES DEDH-EXPIRY-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-FILLER          PIC X(23).
