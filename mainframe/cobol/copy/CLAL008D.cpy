      * ==================================================================
      * COPYBOOK : CLAL008D - LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL008D.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(10).
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-PORT-OF-LOADING       PIC X(5).
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-SETTLEMENT-DATE       PIC 9(8).
           05  CLAL-SETTLEMENT-DATE-R REDEFINES CLAL-SETTLEMENT-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAL-COUNTRY-CODE          PIC X(2).
           05  CLAL-FILLER          PIC X(29).
