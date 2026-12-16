      * ==================================================================
      * COPYBOOK : LEDF04BP - BALTIC FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF04BP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(12).
           05  LEDF-SETTLEMENT-DATE       PIC 9(8).
           05  LEDF-SETTLEMENT-DATE-R REDEFINES LEDF-SETTLEMENT-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-CREATED-TS            PIC X(26).
           05  LEDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDF-EXPIRY-DATE           PIC 9(8).
           05  LEDF-EXPIRY-DATE-R REDEFINES LEDF-EXPIRY-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-LIEN-FLAG             PIC X.
           05  LEDF-VOYAGE-REF            PIC X(16).
           05  LEDF-APPROVED-FLAG         PIC X.
           05  LEDF-FILLER          PIC X(29).
