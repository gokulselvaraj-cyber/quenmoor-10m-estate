      * ==================================================================
      * COPYBOOK : SURC05DS - EMEA1CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC05DS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(16).
           05  SURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-EXPIRY-DATE           PIC 9(8).
           05  SURC-EXPIRY-DATE-R REDEFINES SURC-EXPIRY-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-VESSEL-NAME           PIC X(40).
           05  SURC-APPROVED-FLAG         PIC X.
           05  SURC-STATUS-CODE           PIC X(3).
           05  SURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-INSURED-NAME          PIC X(60).
           05  SURC-UPDATED-TS            PIC X(26).
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURC-TREATY-REF            PIC X(12).
           05  SURC-FILLER          PIC X(32).
