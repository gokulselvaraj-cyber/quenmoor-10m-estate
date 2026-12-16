      * ==================================================================
      * COPYBOOK : INSO05WS - APAC1OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO05WS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-PORT-OF-LOADING       PIC X(5).
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-SETTLEMENT-DATE       PIC 9(8).
           05  INSO-SETTLEMENT-DATE-R REDEFINES INSO-SETTLEMENT-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-FILLER          PIC X(20).
