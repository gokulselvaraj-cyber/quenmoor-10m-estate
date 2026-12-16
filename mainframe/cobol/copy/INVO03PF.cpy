      * ==================================================================
      * COPYBOOK : INVO03PF - GULF OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO03PF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(10).
           05  INVO-PORT-OF-DISCHARGE     PIC X(5).
           05  INVO-LINE-COUNT            PIC S9(9) COMP.
           05  INVO-VESSEL-NAME           PIC X(40).
           05  INVO-SETTLEMENT-DATE       PIC 9(8).
           05  INVO-SETTLEMENT-DATE-R REDEFINES INVO-SETTLEMENT-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-QUANTITY              PIC S9(9) COMP.
           05  INVO-EXPIRY-DATE           PIC 9(8).
           05  INVO-EXPIRY-DATE-R REDEFINES INVO-EXPIRY-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVO-VOYAGE-REF            PIC X(16).
           05  INVO-FILLER          PIC X(19).
