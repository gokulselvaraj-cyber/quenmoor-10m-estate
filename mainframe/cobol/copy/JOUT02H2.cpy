      * ==================================================================
      * COPYBOOK : JOUT02H2 - NORDIC TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT02H2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUT-LIEN-FLAG             PIC X.
           05  JOUT-PERIL-CODE            PIC X(4).
           05  JOUT-EXPIRY-DATE           PIC 9(8).
           05  JOUT-EXPIRY-DATE-R REDEFINES JOUT-EXPIRY-DATE.
               10  JOUT-YYYY  PIC 9(4).
               10  JOUT-MM    PIC 99.
               10  JOUT-DD    PIC 99.
           05  JOUT-CREATED-BY            PIC X(12).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-UPDATED-TS            PIC X(26).
           05  JOUT-FILLER          PIC X(30).
