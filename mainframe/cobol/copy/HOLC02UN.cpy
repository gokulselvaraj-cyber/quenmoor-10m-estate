      * ==================================================================
      * COPYBOOK : HOLC02UN - IBERIA CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC02UN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(10).
           05  HOLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLC-PRIORITY              PIC S9(9) COMP.
           05  HOLC-TREATY-REF            PIC X(12).
           05  HOLC-VESSEL-NAME           PIC X(40).
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLC-BROKER-REF            PIC X(14).
           05  HOLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLC-FILLER          PIC X(39).
