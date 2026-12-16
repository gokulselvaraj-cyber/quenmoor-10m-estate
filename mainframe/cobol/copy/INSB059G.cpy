      * ==================================================================
      * COPYBOOK : INSB059G - EMEA1BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB059G.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSB-CARGO-CLASS           PIC X(4).
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-PORT-OF-LOADING       PIC X(5).
           05  INSB-INSURED-NAME          PIC X(60).
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-FILLER          PIC X(20).
