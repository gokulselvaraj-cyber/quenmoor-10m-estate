      * ==================================================================
      * COPYBOOK : HOLC00MN - EMEA CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC00MN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-TREATY-REF            PIC X(12).
           05  HOLC-CONTACT-EMAIL         PIC X(80).
           05  HOLC-UPDATED-TS            PIC X(26).
           05  HOLC-CARGO-CLASS           PIC X(4).
           05  HOLC-LIEN-FLAG             PIC X.
           05  HOLC-CURRENCY-CODE         PIC X(3).
           05  HOLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLC-INSURED-NAME          PIC X(60).
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-PORT-OF-LOADING       PIC X(5).
           05  HOLC-FILLER          PIC X(39).
