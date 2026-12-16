      * ==================================================================
      * COPYBOOK : DEDF06T7 - NORDIC1FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF06T7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(12).
           05  DEDF-VOYAGE-REF            PIC X(16).
           05  DEDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDF-BROKER-REF            PIC X(14).
           05  DEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDF-CARGO-CLASS           PIC X(4).
           05  DEDF-UPDATED-TS            PIC X(26).
           05  DEDF-TREATY-REF            PIC X(12).
           05  DEDF-CREATED-TS            PIC X(26).
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-FILLER          PIC X(35).
