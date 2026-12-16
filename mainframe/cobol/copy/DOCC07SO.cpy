      * ==================================================================
      * COPYBOOK : DOCC07SO - GULF1CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC07SO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(16).
           05  DOCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCC-BROKER-REF            PIC X(14).
           05  DOCC-CONTACT-EMAIL         PIC X(80).
           05  DOCC-EXPIRY-DATE           PIC 9(8).
           05  DOCC-EXPIRY-DATE-R REDEFINES DOCC-EXPIRY-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-CANCELLED-FLAG        PIC X.
           05  DOCC-TREATY-REF            PIC X(12).
           05  DOCC-VESSEL-NAME           PIC X(40).
           05  DOCC-CURRENCY-CODE         PIC X(3).
           05  DOCC-VOYAGE-REF            PIC X(16).
           05  DOCC-FILLER          PIC X(16).
