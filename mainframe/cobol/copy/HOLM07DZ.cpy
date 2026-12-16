      * ==================================================================
      * COPYBOOK : HOLM07DZ - IBERIA1MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM07DZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(12).
           05  HOLM-CARGO-CLASS           PIC X(4).
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-APPROVED-FLAG         PIC X.
           05  HOLM-CREATED-TS            PIC X(26).
           05  HOLM-PRIORITY              PIC S9(9) COMP.
           05  HOLM-SURVEYOR-REF          PIC X(12).
           05  HOLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-REMARKS               PIC X(120).
           05  HOLM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLM-TREATY-REF            PIC X(12).
           05  HOLM-FILLER          PIC X(39).
