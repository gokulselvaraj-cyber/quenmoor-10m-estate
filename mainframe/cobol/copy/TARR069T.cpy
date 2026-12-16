      * ==================================================================
      * COPYBOOK : TARR069T - AMER1REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR069T.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(12).
           05  TARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARR-PRIORITY              PIC S9(9) COMP.
           05  TARR-VOYAGE-REF            PIC X(16).
           05  TARR-SURVEYOR-REF          PIC X(12).
           05  TARR-VESSEL-NAME           PIC X(40).
           05  TARR-LIEN-FLAG             PIC X.
           05  TARR-QUANTITY              PIC S9(9) COMP.
           05  TARR-EXPIRY-DATE           PIC 9(8).
           05  TARR-EXPIRY-DATE-R REDEFINES TARR-EXPIRY-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-PERIL-CODE            PIC X(4).
           05  TARR-FILLER          PIC X(33).
