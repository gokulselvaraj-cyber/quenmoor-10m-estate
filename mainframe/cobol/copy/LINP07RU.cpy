      * ==================================================================
      * COPYBOOK : LINP07RU - IBERIA1PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP07RU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(10).
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-PRIORITY              PIC S9(9) COMP.
           05  LINP-UPDATED-TS            PIC X(26).
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINP-SURVEYOR-REF          PIC X(12).
           05  LINP-EFFECTIVE-DATE        PIC 9(8).
           05  LINP-EFFECTIVE-DATE-R REDEFINES LINP-EFFECTIVE-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINP-CANCELLED-FLAG        PIC X.
           05  LINP-FILLER          PIC X(34).
