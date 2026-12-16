      * ==================================================================
      * COPYBOOK : INSC07BY - IBERIA1CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC07BY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-FILLER          PIC X(38).
