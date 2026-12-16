      * ==================================================================
      * COPYBOOK : CANH07KU - IBERIA1HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH07KU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(12).
           05  CANH-COUNTRY-CODE          PIC X(2).
           05  CANH-EXPIRY-DATE           PIC 9(8).
           05  CANH-EXPIRY-DATE-R REDEFINES CANH-EXPIRY-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-VESSEL-NAME           PIC X(40).
           05  CANH-CARGO-CLASS           PIC X(4).
           05  CANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-PRIORITY              PIC S9(9) COMP.
           05  CANH-LINE-COUNT            PIC S9(9) COMP.
           05  CANH-CREATED-TS            PIC X(26).
           05  CANH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANH-STATUS-CODE           PIC X(3).
           05  CANH-FILLER          PIC X(22).
