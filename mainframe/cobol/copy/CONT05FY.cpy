      * ==================================================================
      * COPYBOOK : CONT05FY - EMEA1TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT05FY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(12).
           05  CONT-EFFECTIVE-DATE        PIC 9(8).
           05  CONT-EFFECTIVE-DATE-R REDEFINES CONT-EFFECTIVE-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONT-CARGO-CLASS           PIC X(4).
           05  CONT-PERIL-CODE            PIC X(4).
           05  CONT-BROKER-REF            PIC X(14).
           05  CONT-LINE-COUNT            PIC S9(9) COMP.
           05  CONT-CREATED-BY            PIC X(12).
           05  CONT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-FILLER          PIC X(38).
