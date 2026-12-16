      * ==================================================================
      * COPYBOOK : CESF02EJ - NORDIC FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF02EJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(10).
           05  CESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESF-REMARKS               PIC X(120).
           05  CESF-CURRENCY-CODE         PIC X(3).
           05  CESF-UPDATED-TS            PIC X(26).
           05  CESF-LINE-COUNT            PIC S9(9) COMP.
           05  CESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESF-TREATY-REF            PIC X(12).
           05  CESF-CARGO-CLASS           PIC X(4).
           05  CESF-APPROVED-FLAG         PIC X.
           05  CESF-QUANTITY              PIC S9(9) COMP.
           05  CESF-BROKER-REF            PIC X(14).
           05  CESF-LIEN-FLAG             PIC X.
           05  CESF-FILLER          PIC X(35).
