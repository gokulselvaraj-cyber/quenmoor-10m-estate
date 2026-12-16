      * ==================================================================
      * COPYBOOK : PERC0457 - BALTIC CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC0457.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(16).
           05  PERC-UPDATED-TS            PIC X(26).
           05  PERC-EFFECTIVE-DATE        PIC 9(8).
           05  PERC-EFFECTIVE-DATE-R REDEFINES PERC-EFFECTIVE-DATE.
               10  PERC-YYYY  PIC 9(4).
               10  PERC-MM    PIC 99.
               10  PERC-DD    PIC 99.
           05  PERC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERC-CREATED-BY            PIC X(12).
           05  PERC-BROKER-REF            PIC X(14).
           05  PERC-APPROVED-FLAG         PIC X.
           05  PERC-PORT-OF-LOADING       PIC X(5).
           05  PERC-SURVEYOR-REF          PIC X(12).
           05  PERC-FILLER          PIC X(35).
