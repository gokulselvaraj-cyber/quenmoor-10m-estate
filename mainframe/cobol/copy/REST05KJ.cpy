      * ==================================================================
      * COPYBOOK : REST05KJ - APAC1TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST05KJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REST-CARGO-CLASS           PIC X(4).
           05  REST-CURRENCY-CODE         PIC X(3).
           05  REST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REST-EXPIRY-DATE           PIC 9(8).
           05  REST-EXPIRY-DATE-R REDEFINES REST-EXPIRY-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-CANCELLED-FLAG        PIC X.
           05  REST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-FILLER          PIC X(35).
