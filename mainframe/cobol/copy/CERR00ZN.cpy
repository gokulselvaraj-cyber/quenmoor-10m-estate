      * ==================================================================
      * COPYBOOK : CERR00ZN - EMEA REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR00ZN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(10).
           05  CERR-COUNTRY-CODE          PIC X(2).
           05  CERR-CURRENCY-CODE         PIC X(3).
           05  CERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERR-UPDATED-TS            PIC X(26).
           05  CERR-CONTACT-EMAIL         PIC X(80).
           05  CERR-QUANTITY              PIC S9(9) COMP.
           05  CERR-CREATED-BY            PIC X(12).
           05  CERR-LINE-COUNT            PIC S9(9) COMP.
           05  CERR-PORT-OF-DISCHARGE     PIC X(5).
           05  CERR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERR-EFFECTIVE-DATE        PIC 9(8).
           05  CERR-EFFECTIVE-DATE-R REDEFINES CERR-EFFECTIVE-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-FILLER          PIC X(27).
