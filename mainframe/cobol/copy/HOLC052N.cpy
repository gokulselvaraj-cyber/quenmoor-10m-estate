      * ==================================================================
      * COPYBOOK : HOLC052N - EMEA1CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC052N.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-BROKER-REF            PIC X(14).
           05  HOLC-STATUS-CODE           PIC X(3).
           05  HOLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLC-CREATED-BY            PIC X(12).
           05  HOLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-SURVEYOR-REF          PIC X(12).
           05  HOLC-FILLER          PIC X(39).
