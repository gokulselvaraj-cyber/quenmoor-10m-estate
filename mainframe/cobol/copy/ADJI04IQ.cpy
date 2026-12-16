      * ==================================================================
      * COPYBOOK : ADJI04IQ - LEVANT INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI04IQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-SETTLEMENT-DATE       PIC 9(8).
           05  ADJI-SETTLEMENT-DATE-R REDEFINES ADJI-SETTLEMENT-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-LINE-COUNT            PIC S9(9) COMP.
           05  ADJI-PRIORITY              PIC S9(9) COMP.
           05  ADJI-COUNTRY-CODE          PIC X(2).
           05  ADJI-CANCELLED-FLAG        PIC X.
           05  ADJI-CARGO-CLASS           PIC X(4).
           05  ADJI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJI-FILLER          PIC X(18).
