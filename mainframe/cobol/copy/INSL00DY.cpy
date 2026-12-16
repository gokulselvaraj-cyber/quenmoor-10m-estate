      * ==================================================================
      * COPYBOOK : INSL00DY - LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL00DY.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-CARGO-CLASS           PIC X(4).
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-FILLER          PIC X(38).
