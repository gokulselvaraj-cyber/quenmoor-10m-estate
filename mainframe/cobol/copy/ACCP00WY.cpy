      * ==================================================================
      * COPYBOOK : ACCP00WY - EMEA PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP00WY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(10).
           05  ACCP-EXPIRY-DATE           PIC 9(8).
           05  ACCP-EXPIRY-DATE-R REDEFINES ACCP-EXPIRY-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCP-UPDATED-TS            PIC X(26).
           05  ACCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCP-CARGO-CLASS           PIC X(4).
           05  ACCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCP-INSURED-NAME          PIC X(60).
           05  ACCP-BROKER-REF            PIC X(14).
           05  ACCP-CURRENCY-CODE         PIC X(3).
           05  ACCP-FILLER          PIC X(26).
