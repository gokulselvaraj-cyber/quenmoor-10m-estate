      * ==================================================================
      * COPYBOOK : AUDL011W - EMEA LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL011W.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(10).
           05  AUDL-PERIL-CODE            PIC X(4).
           05  AUDL-LIEN-FLAG             PIC X.
           05  AUDL-SETTLEMENT-DATE       PIC 9(8).
           05  AUDL-SETTLEMENT-DATE-R REDEFINES AUDL-SETTLEMENT-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-CANCELLED-FLAG        PIC X.
           05  AUDL-COUNTRY-CODE          PIC X(2).
           05  AUDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDL-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-UPDATED-TS            PIC X(26).
           05  AUDL-FILLER          PIC X(36).
