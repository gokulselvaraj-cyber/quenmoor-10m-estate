      * ==================================================================
      * COPYBOOK : ADJC07PQ - IBERIA1CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC07PQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-STATUS-CODE           PIC X(3).
           05  ADJC-UPDATED-TS            PIC X(26).
           05  ADJC-EFFECTIVE-DATE        PIC 9(8).
           05  ADJC-EFFECTIVE-DATE-R REDEFINES ADJC-EFFECTIVE-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-PORT-OF-LOADING       PIC X(5).
           05  ADJC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-BROKER-REF            PIC X(14).
           05  ADJC-APPROVED-FLAG         PIC X.
           05  ADJC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJC-VOYAGE-REF            PIC X(16).
           05  ADJC-FILLER          PIC X(30).
