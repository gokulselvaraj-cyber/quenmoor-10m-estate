      * ==================================================================
      * COPYBOOK : HOLC05MN - APAC1CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC05MN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(10).
           05  HOLC-VESSEL-NAME           PIC X(40).
           05  HOLC-SETTLEMENT-DATE       PIC 9(8).
           05  HOLC-SETTLEMENT-DATE-R REDEFINES HOLC-SETTLEMENT-DATE.
               10  HOLC-YYYY  PIC 9(4).
               10  HOLC-MM    PIC 99.
               10  HOLC-DD    PIC 99.
           05  HOLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLC-LIEN-FLAG             PIC X.
           05  HOLC-STATUS-CODE           PIC X(3).
           05  HOLC-INSURED-NAME          PIC X(60).
           05  HOLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLC-LINE-COUNT            PIC S9(9) COMP.
           05  HOLC-FILLER          PIC X(39).
