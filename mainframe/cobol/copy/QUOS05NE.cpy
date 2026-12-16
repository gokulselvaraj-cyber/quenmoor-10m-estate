      * ==================================================================
      * COPYBOOK : QUOS05NE - APAC1STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS05NE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-SETTLEMENT-DATE       PIC 9(8).
           05  QUOS-SETTLEMENT-DATE-R REDEFINES QUOS-SETTLEMENT-DATE.
               10  QUOS-YYYY  PIC 9(4).
               10  QUOS-MM    PIC 99.
               10  QUOS-DD    PIC 99.
           05  QUOS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOS-TREATY-REF            PIC X(12).
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-CREATED-BY            PIC X(12).
           05  QUOS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOS-CARGO-CLASS           PIC X(4).
           05  QUOS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-FILLER          PIC X(18).
