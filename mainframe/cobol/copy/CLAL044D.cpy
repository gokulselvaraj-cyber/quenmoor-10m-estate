      * ==================================================================
      * COPYBOOK : CLAL044D - BALTIC LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL044D.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-EXPIRY-DATE           PIC 9(8).
           05  CLAL-EXPIRY-DATE-R REDEFINES CLAL-EXPIRY-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAL-FILLER          PIC X(29).
