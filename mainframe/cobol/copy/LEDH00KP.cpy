      * ==================================================================
      * COPYBOOK : LEDH00KP - EMEA HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH00KP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(10).
           05  LEDH-CREATED-BY            PIC X(12).
           05  LEDH-SURVEYOR-REF          PIC X(12).
           05  LEDH-LIEN-FLAG             PIC X.
           05  LEDH-STATUS-CODE           PIC X(3).
           05  LEDH-TREATY-REF            PIC X(12).
           05  LEDH-REMARKS               PIC X(120).
           05  LEDH-COUNTRY-CODE          PIC X(2).
           05  LEDH-SETTLEMENT-DATE       PIC 9(8).
           05  LEDH-SETTLEMENT-DATE-R REDEFINES LEDH-SETTLEMENT-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDH-FILLER          PIC X(17).
