      * ==================================================================
      * COPYBOOK : PERC00T7 - EMEA CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC00T7.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(12).
           05  PERC-STATUS-CODE           PIC X(3).
           05  PERC-INSURED-NAME          PIC X(60).
           05  PERC-SETTLEMENT-DATE       PIC 9(8).
           05  PERC-SETTLEMENT-DATE-R REDEFINES PERC-SETTLEMENT-DATE.
               10  PERC-YYYY  PIC 9(4).
               10  PERC-MM    PIC 99.
               10  PERC-DD    PIC 99.
           05  PERC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERC-CREATED-TS            PIC X(26).
           05  PERC-LIEN-FLAG             PIC X.
           05  PERC-VOYAGE-REF            PIC X(16).
           05  PERC-FILLER          PIC X(35).
