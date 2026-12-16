      * ==================================================================
      * COPYBOOK : QUOI029Q - NORDIC INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI029Q.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(12).
           05  QUOI-REMARKS               PIC X(120).
           05  QUOI-VESSEL-NAME           PIC X(40).
           05  QUOI-APPROVED-FLAG         PIC X.
           05  QUOI-COUNTRY-CODE          PIC X(2).
           05  QUOI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOI-UPDATED-TS            PIC X(26).
           05  QUOI-CREATED-BY            PIC X(12).
           05  QUOI-CARGO-CLASS           PIC X(4).
           05  QUOI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOI-CANCELLED-FLAG        PIC X.
           05  QUOI-FILLER          PIC X(30).
