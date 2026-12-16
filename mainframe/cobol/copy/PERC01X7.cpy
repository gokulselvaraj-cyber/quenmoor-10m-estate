      * ==================================================================
      * COPYBOOK : PERC01X7 - AMER CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC01X7.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(16).
           05  PERC-BROKER-REF            PIC X(14).
           05  PERC-CREATED-TS            PIC X(26).
           05  PERC-VOYAGE-REF            PIC X(16).
           05  PERC-CANCELLED-FLAG        PIC X.
           05  PERC-LINE-COUNT            PIC S9(9) COMP.
           05  PERC-QUANTITY              PIC S9(9) COMP.
           05  PERC-PORT-OF-DISCHARGE     PIC X(5).
           05  PERC-PRIORITY              PIC S9(9) COMP.
           05  PERC-SURVEYOR-REF          PIC X(12).
           05  PERC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERC-TREATY-REF            PIC X(12).
           05  PERC-EXPIRY-DATE           PIC 9(8).
           05  PERC-EXPIRY-DATE-R REDEFINES PERC-EXPIRY-DATE.
               10  PERC-YYYY  PIC 9(4).
               10  PERC-MM    PIC 99.
               10  PERC-DD    PIC 99.
           05  PERC-FILLER          PIC X(35).
