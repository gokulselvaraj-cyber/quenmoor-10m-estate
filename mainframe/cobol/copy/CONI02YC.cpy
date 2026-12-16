      * ==================================================================
      * COPYBOOK : CONI02YC - IBERIA INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI02YC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONI-BROKER-REF            PIC X(14).
           05  CONI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONI-INSURED-NAME          PIC X(60).
           05  CONI-CONTACT-EMAIL         PIC X(80).
           05  CONI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONI-CANCELLED-FLAG        PIC X.
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-EFFECTIVE-DATE        PIC 9(8).
           05  CONI-EFFECTIVE-DATE-R REDEFINES CONI-EFFECTIVE-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-COUNTRY-CODE          PIC X(2).
           05  CONI-FILLER          PIC X(28).
