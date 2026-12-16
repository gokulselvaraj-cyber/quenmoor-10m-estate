      * ==================================================================
      * COPYBOOK : LEDH03WP - BALTIC HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH03WP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(10).
           05  LEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDH-EXPIRY-DATE           PIC 9(8).
           05  LEDH-EXPIRY-DATE-R REDEFINES LEDH-EXPIRY-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-LIEN-FLAG             PIC X.
           05  LEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDH-BROKER-REF            PIC X(14).
           05  LEDH-REMARKS               PIC X(120).
           05  LEDH-STATUS-CODE           PIC X(3).
           05  LEDH-SETTLEMENT-DATE       PIC 9(8).
           05  LEDH-SETTLEMENT-DATE-R REDEFINES LEDH-SETTLEMENT-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDH-CREATED-BY            PIC X(12).
           05  LEDH-FILLER          PIC X(17).
