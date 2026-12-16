      * ==================================================================
      * COPYBOOK : WART05YN - APAC1TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART05YN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(12).
           05  WART-TREATY-REF            PIC X(12).
           05  WART-SURVEYOR-REF          PIC X(12).
           05  WART-BROKER-REF            PIC X(14).
           05  WART-LINE-COUNT            PIC S9(9) COMP.
           05  WART-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WART-CREATED-TS            PIC X(26).
           05  WART-EXPIRY-DATE           PIC 9(8).
           05  WART-EXPIRY-DATE-R REDEFINES WART-EXPIRY-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WART-CARGO-CLASS           PIC X(4).
           05  WART-FILLER          PIC X(39).
