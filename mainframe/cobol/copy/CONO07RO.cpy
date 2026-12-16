      * ==================================================================
      * COPYBOOK : CONO07RO - IBERIA1OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO07RO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(10).
           05  CONO-SETTLEMENT-DATE       PIC 9(8).
           05  CONO-SETTLEMENT-DATE-R REDEFINES CONO-SETTLEMENT-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-BROKER-REF            PIC X(14).
           05  CONO-PRIORITY              PIC S9(9) COMP.
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CARGO-CLASS           PIC X(4).
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-SURVEYOR-REF          PIC X(12).
           05  CONO-FILLER          PIC X(28).
