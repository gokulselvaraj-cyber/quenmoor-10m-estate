      * ==================================================================
      * COPYBOOK : PERO05RJ - APAC1OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO05RJ.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(10).
           05  PERO-CONTACT-EMAIL         PIC X(80).
           05  PERO-SETTLEMENT-DATE       PIC 9(8).
           05  PERO-SETTLEMENT-DATE-R REDEFINES PERO-SETTLEMENT-DATE.
               10  PERO-YYYY  PIC 9(4).
               10  PERO-MM    PIC 99.
               10  PERO-DD    PIC 99.
           05  PERO-CREATED-TS            PIC X(26).
           05  PERO-CANCELLED-FLAG        PIC X.
           05  PERO-CARGO-CLASS           PIC X(4).
           05  PERO-LIEN-FLAG             PIC X.
           05  PERO-EFFECTIVE-DATE        PIC 9(8).
           05  PERO-EFFECTIVE-DATE-R REDEFINES PERO-EFFECTIVE-DATE.
               10  PERO-YYYY  PIC 9(4).
               10  PERO-MM    PIC 99.
               10  PERO-DD    PIC 99.
           05  PERO-LINE-COUNT            PIC S9(9) COMP.
           05  PERO-REMARKS               PIC X(120).
           05  PERO-BROKER-REF            PIC X(14).
           05  PERO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERO-FILLER          PIC X(23).
