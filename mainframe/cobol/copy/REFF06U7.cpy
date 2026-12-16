      * ==================================================================
      * COPYBOOK : REFF06U7 - NORDIC1FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF06U7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(16).
           05  REFF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFF-LINE-COUNT            PIC S9(9) COMP.
           05  REFF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFF-BROKER-REF            PIC X(14).
           05  REFF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFF-SETTLEMENT-DATE       PIC 9(8).
           05  REFF-SETTLEMENT-DATE-R REDEFINES REFF-SETTLEMENT-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-CARGO-CLASS           PIC X(4).
           05  REFF-VOYAGE-REF            PIC X(16).
           05  REFF-VESSEL-NAME           PIC X(40).
           05  REFF-CURRENCY-CODE         PIC X(3).
           05  REFF-FILLER          PIC X(23).
