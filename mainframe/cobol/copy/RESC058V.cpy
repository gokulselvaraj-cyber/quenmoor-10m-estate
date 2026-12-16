      * ==================================================================
      * COPYBOOK : RESC058V - EMEA1CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC058V.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(12).
           05  RESC-PERIL-CODE            PIC X(4).
           05  RESC-VESSEL-NAME           PIC X(40).
           05  RESC-EFFECTIVE-DATE        PIC 9(8).
           05  RESC-EFFECTIVE-DATE-R REDEFINES RESC-EFFECTIVE-DATE.
               10  RESC-YYYY  PIC 9(4).
               10  RESC-MM    PIC 99.
               10  RESC-DD    PIC 99.
           05  RESC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESC-PORT-OF-DISCHARGE     PIC X(5).
           05  RESC-UPDATED-TS            PIC X(26).
           05  RESC-CREATED-TS            PIC X(26).
           05  RESC-STATUS-CODE           PIC X(3).
           05  RESC-CONTACT-EMAIL         PIC X(80).
           05  RESC-LINE-COUNT            PIC S9(9) COMP.
           05  RESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESC-CREATED-BY            PIC X(12).
           05  RESC-FILLER          PIC X(23).
