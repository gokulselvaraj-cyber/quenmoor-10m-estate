      * ==================================================================
      * COPYBOOK : PERC0097 - CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC0097.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(10).
           05  PERC-INSURED-NAME          PIC X(60).
           05  PERC-PORT-OF-LOADING       PIC X(5).
           05  PERC-STATUS-CODE           PIC X(3).
           05  PERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERC-LINE-COUNT            PIC S9(9) COMP.
           05  PERC-VOYAGE-REF            PIC X(16).
           05  PERC-CREATED-TS            PIC X(26).
           05  PERC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERC-FILLER          PIC X(35).
