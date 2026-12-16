      * ==================================================================
      * COPYBOOK : HOLB03TN - GULF BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB03TN.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLB-CANCELLED-FLAG        PIC X.
           05  HOLB-PERIL-CODE            PIC X(4).
           05  HOLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLB-INSURED-NAME          PIC X(60).
           05  HOLB-CURRENCY-CODE         PIC X(3).
           05  HOLB-COUNTRY-CODE          PIC X(2).
           05  HOLB-LINE-COUNT            PIC S9(9) COMP.
           05  HOLB-CARGO-CLASS           PIC X(4).
           05  HOLB-VOYAGE-REF            PIC X(16).
           05  HOLB-CONTACT-EMAIL         PIC X(80).
           05  HOLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLB-FILLER          PIC X(27).
