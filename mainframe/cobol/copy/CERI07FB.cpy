      * ==================================================================
      * COPYBOOK : CERI07FB - IBERIA1INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI07FB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(10).
           05  CERI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERI-CANCELLED-FLAG        PIC X.
           05  CERI-CURRENCY-CODE         PIC X(3).
           05  CERI-UPDATED-TS            PIC X(26).
           05  CERI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERI-BROKER-REF            PIC X(14).
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-INSURED-NAME          PIC X(60).
           05  CERI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERI-EXPIRY-DATE           PIC 9(8).
           05  CERI-EXPIRY-DATE-R REDEFINES CERI-EXPIRY-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-FILLER          PIC X(39).
