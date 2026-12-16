      * ==================================================================
      * COPYBOOK : ADJC03TQ - GULF CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC03TQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-CONTACT-EMAIL         PIC X(80).
           05  ADJC-CREATED-TS            PIC X(26).
           05  ADJC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-LINE-COUNT            PIC S9(9) COMP.
           05  ADJC-STATUS-CODE           PIC X(3).
           05  ADJC-TREATY-REF            PIC X(12).
           05  ADJC-UPDATED-TS            PIC X(26).
           05  ADJC-EXPIRY-DATE           PIC 9(8).
           05  ADJC-EXPIRY-DATE-R REDEFINES ADJC-EXPIRY-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJC-BROKER-REF            PIC X(14).
           05  ADJC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJC-LIEN-FLAG             PIC X.
           05  ADJC-FILLER          PIC X(30).
