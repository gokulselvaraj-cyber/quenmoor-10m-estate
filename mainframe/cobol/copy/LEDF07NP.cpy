      * ==================================================================
      * COPYBOOK : LEDF07NP - IBERIA1FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF07NP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(16).
           05  LEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDF-UPDATED-TS            PIC X(26).
           05  LEDF-EXPIRY-DATE           PIC 9(8).
           05  LEDF-EXPIRY-DATE-R REDEFINES LEDF-EXPIRY-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-STATUS-CODE           PIC X(3).
           05  LEDF-APPROVED-FLAG         PIC X.
           05  LEDF-PRIORITY              PIC S9(9) COMP.
           05  LEDF-CANCELLED-FLAG        PIC X.
           05  LEDF-FILLER          PIC X(29).
