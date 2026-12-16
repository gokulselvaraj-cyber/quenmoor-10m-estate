      * ==================================================================
      * COPYBOOK : RESO0437 - BALTIC OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO0437.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(12).
           05  RESO-QUANTITY              PIC S9(9) COMP.
           05  RESO-CURRENCY-CODE         PIC X(3).
           05  RESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-REMARKS               PIC X(120).
           05  RESO-UPDATED-TS            PIC X(26).
           05  RESO-CREATED-BY            PIC X(12).
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESO-CANCELLED-FLAG        PIC X.
           05  RESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESO-FILLER          PIC X(35).
