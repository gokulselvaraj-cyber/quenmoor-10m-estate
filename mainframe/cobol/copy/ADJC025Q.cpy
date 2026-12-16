      * ==================================================================
      * COPYBOOK : ADJC025Q - AMER CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC025Q.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-REMARKS               PIC X(120).
           05  ADJC-CONTACT-EMAIL         PIC X(80).
           05  ADJC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJC-LIEN-FLAG             PIC X.
           05  ADJC-CURRENCY-CODE         PIC X(3).
           05  ADJC-VESSEL-NAME           PIC X(40).
           05  ADJC-EXPIRY-DATE           PIC 9(8).
           05  ADJC-EXPIRY-DATE-R REDEFINES ADJC-EXPIRY-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-FILLER          PIC X(30).
