      * ==================================================================
      * COPYBOOK : ADJC00HQ - CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC00HQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(16).
           05  ADJC-QUANTITY              PIC S9(9) COMP.
           05  ADJC-CONTACT-EMAIL         PIC X(80).
           05  ADJC-CANCELLED-FLAG        PIC X.
           05  ADJC-LIEN-FLAG             PIC X.
           05  ADJC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-REMARKS               PIC X(120).
           05  ADJC-CREATED-TS            PIC X(26).
           05  ADJC-FILLER          PIC X(30).
