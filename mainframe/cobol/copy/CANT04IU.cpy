      * ==================================================================
      * COPYBOOK : CANT04IU - LEVANT TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT04IU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(16).
           05  CANT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-REMARKS               PIC X(120).
           05  CANT-VESSEL-NAME           PIC X(40).
           05  CANT-PRIORITY              PIC S9(9) COMP.
           05  CANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANT-QUANTITY              PIC S9(9) COMP.
           05  CANT-CARGO-CLASS           PIC X(4).
           05  CANT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANT-CURRENCY-CODE         PIC X(3).
           05  CANT-EXPIRY-DATE           PIC 9(8).
           05  CANT-EXPIRY-DATE-R REDEFINES CANT-EXPIRY-DATE.
               10  CANT-YYYY  PIC 9(4).
               10  CANT-MM    PIC 99.
               10  CANT-DD    PIC 99.
           05  CANT-FILLER          PIC X(22).
