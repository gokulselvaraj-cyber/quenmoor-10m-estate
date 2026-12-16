      * ==================================================================
      * COPYBOOK : POLR049C - BALTIC REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR049C.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-EXPIRY-DATE           PIC 9(8).
           05  POLR-EXPIRY-DATE-R REDEFINES POLR-EXPIRY-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-BROKER-REF            PIC X(14).
           05  POLR-SETTLEMENT-DATE       PIC 9(8).
           05  POLR-SETTLEMENT-DATE-R REDEFINES POLR-SETTLEMENT-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLR-QUANTITY              PIC S9(9) COMP.
           05  POLR-CREATED-BY            PIC X(12).
           05  POLR-PERIL-CODE            PIC X(4).
           05  POLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLR-COUNTRY-CODE          PIC X(2).
           05  POLR-FILLER          PIC X(16).
