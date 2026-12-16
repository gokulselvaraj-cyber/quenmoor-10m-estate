      * ==================================================================
      * COPYBOOK : LEDH07SP - GULF1HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH07SP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(12).
           05  LEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDH-PERIL-CODE            PIC X(4).
           05  LEDH-EXPIRY-DATE           PIC 9(8).
           05  LEDH-EXPIRY-DATE-R REDEFINES LEDH-EXPIRY-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-INSURED-NAME          PIC X(60).
           05  LEDH-CREATED-TS            PIC X(26).
           05  LEDH-APPROVED-FLAG         PIC X.
           05  LEDH-TREATY-REF            PIC X(12).
           05  LEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDH-LIEN-FLAG             PIC X.
           05  LEDH-CREATED-BY            PIC X(12).
           05  LEDH-UPDATED-TS            PIC X(26).
           05  LEDH-STATUS-CODE           PIC X(3).
           05  LEDH-FILLER          PIC X(17).
