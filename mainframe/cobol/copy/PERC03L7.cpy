      * ==================================================================
      * COPYBOOK : PERC03L7 - GULF CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC03L7.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(16).
           05  PERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERC-LINE-COUNT            PIC S9(9) COMP.
           05  PERC-UPDATED-TS            PIC X(26).
           05  PERC-CONTACT-EMAIL         PIC X(80).
           05  PERC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERC-VOYAGE-REF            PIC X(16).
           05  PERC-SURVEYOR-REF          PIC X(12).
           05  PERC-FILLER          PIC X(35).
