      * ==================================================================
      * COPYBOOK : POLC0640 - AMER1CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC0640.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(10).
           05  POLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLC-CREATED-BY            PIC X(12).
           05  POLC-CREATED-TS            PIC X(26).
           05  POLC-TREATY-REF            PIC X(12).
           05  POLC-CANCELLED-FLAG        PIC X.
           05  POLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-COUNTRY-CODE          PIC X(2).
           05  POLC-EFFECTIVE-DATE        PIC 9(8).
           05  POLC-EFFECTIVE-DATE-R REDEFINES POLC-EFFECTIVE-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-CONTACT-EMAIL         PIC X(80).
           05  POLC-FILLER          PIC X(16).
