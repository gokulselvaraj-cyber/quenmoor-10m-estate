      * ==================================================================
      * COPYBOOK : TREC02YW - IBERIA CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC02YW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(12).
           05  TREC-SETTLEMENT-DATE       PIC 9(8).
           05  TREC-SETTLEMENT-DATE-R REDEFINES TREC-SETTLEMENT-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-PRIORITY              PIC S9(9) COMP.
           05  TREC-SURVEYOR-REF          PIC X(12).
           05  TREC-EXPIRY-DATE           PIC 9(8).
           05  TREC-EXPIRY-DATE-R REDEFINES TREC-EXPIRY-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-TREATY-REF            PIC X(12).
           05  TREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREC-PORT-OF-DISCHARGE     PIC X(5).
           05  TREC-EFFECTIVE-DATE        PIC 9(8).
           05  TREC-EFFECTIVE-DATE-R REDEFINES TREC-EFFECTIVE-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREC-VESSEL-NAME           PIC X(40).
           05  TREC-FILLER          PIC X(24).
