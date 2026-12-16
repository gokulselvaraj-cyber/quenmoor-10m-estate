      * ==================================================================
      * COPYBOOK : POLC05K0 - APAC1CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC05K0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(12).
           05  POLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLC-SURVEYOR-REF          PIC X(12).
           05  POLC-APPROVED-FLAG         PIC X.
           05  POLC-LIEN-FLAG             PIC X.
           05  POLC-BROKER-REF            PIC X(14).
           05  POLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLC-EXPIRY-DATE           PIC 9(8).
           05  POLC-EXPIRY-DATE-R REDEFINES POLC-EXPIRY-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLC-COUNTRY-CODE          PIC X(2).
           05  POLC-FILLER          PIC X(16).
