      * ==================================================================
      * COPYBOOK : BINC072S - NORDIC1CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC072S.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(12).
           05  BINC-PORT-OF-LOADING       PIC X(5).
           05  BINC-REMARKS               PIC X(120).
           05  BINC-PRIORITY              PIC S9(9) COMP.
           05  BINC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINC-VESSEL-NAME           PIC X(40).
           05  BINC-VOYAGE-REF            PIC X(16).
           05  BINC-STATUS-CODE           PIC X(3).
           05  BINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINC-CARGO-CLASS           PIC X(4).
           05  BINC-PERIL-CODE            PIC X(4).
           05  BINC-FILLER          PIC X(20).
