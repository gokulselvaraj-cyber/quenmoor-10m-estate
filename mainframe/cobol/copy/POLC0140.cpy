      * ==================================================================
      * COPYBOOK : POLC0140 - APAC CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC0140.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(12).
           05  POLC-CURRENCY-CODE         PIC X(3).
           05  POLC-EXPIRY-DATE           PIC 9(8).
           05  POLC-EXPIRY-DATE-R REDEFINES POLC-EXPIRY-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-CONTACT-EMAIL         PIC X(80).
           05  POLC-PRIORITY              PIC S9(9) COMP.
           05  POLC-CANCELLED-FLAG        PIC X.
           05  POLC-QUANTITY              PIC S9(9) COMP.
           05  POLC-PERIL-CODE            PIC X(4).
           05  POLC-FILLER          PIC X(16).
