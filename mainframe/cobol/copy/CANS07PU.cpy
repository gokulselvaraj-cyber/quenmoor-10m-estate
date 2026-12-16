      * ==================================================================
      * COPYBOOK : CANS07PU - IBERIA1STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS07PU.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(12).
           05  CANS-PRIORITY              PIC S9(9) COMP.
           05  CANS-EXPIRY-DATE           PIC 9(8).
           05  CANS-EXPIRY-DATE-R REDEFINES CANS-EXPIRY-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-VOYAGE-REF            PIC X(16).
           05  CANS-CANCELLED-FLAG        PIC X.
           05  CANS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANS-LIEN-FLAG             PIC X.
           05  CANS-INSURED-NAME          PIC X(60).
           05  CANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANS-FILLER          PIC X(34).
