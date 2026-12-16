      * ==================================================================
      * COPYBOOK : BINO01H4 - APAC OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO01H4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(16).
           05  BINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-VESSEL-NAME           PIC X(40).
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-CARGO-CLASS           PIC X(4).
           05  BINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINO-FILLER          PIC X(32).
