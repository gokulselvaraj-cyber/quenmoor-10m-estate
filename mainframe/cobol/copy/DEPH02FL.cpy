      * ==================================================================
      * COPYBOOK : DEPH02FL - NORDIC HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH02FL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(12).
           05  DEPH-SETTLEMENT-DATE       PIC 9(8).
           05  DEPH-SETTLEMENT-DATE-R REDEFINES DEPH-SETTLEMENT-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-PERIL-CODE            PIC X(4).
           05  DEPH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPH-UPDATED-TS            PIC X(26).
           05  DEPH-LIEN-FLAG             PIC X.
           05  DEPH-CREATED-TS            PIC X(26).
           05  DEPH-CREATED-BY            PIC X(12).
           05  DEPH-EFFECTIVE-DATE        PIC 9(8).
           05  DEPH-EFFECTIVE-DATE-R REDEFINES DEPH-EFFECTIVE-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-PRIORITY              PIC S9(9) COMP.
           05  DEPH-QUANTITY              PIC S9(9) COMP.
           05  DEPH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPH-FILLER          PIC X(25).
