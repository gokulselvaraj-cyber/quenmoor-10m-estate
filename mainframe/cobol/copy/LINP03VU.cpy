      * ==================================================================
      * COPYBOOK : LINP03VU - GULF PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP03VU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(12).
           05  LINP-INSURED-NAME          PIC X(60).
           05  LINP-EFFECTIVE-DATE        PIC 9(8).
           05  LINP-EFFECTIVE-DATE-R REDEFINES LINP-EFFECTIVE-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-QUANTITY              PIC S9(9) COMP.
           05  LINP-BROKER-REF            PIC X(14).
           05  LINP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINP-UPDATED-TS            PIC X(26).
           05  LINP-SURVEYOR-REF          PIC X(12).
           05  LINP-FILLER          PIC X(34).
