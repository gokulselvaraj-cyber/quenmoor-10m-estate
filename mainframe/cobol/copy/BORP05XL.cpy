      * ==================================================================
      * COPYBOOK : BORP05XL - APAC1PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP05XL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(16).
           05  BORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORP-SETTLEMENT-DATE       PIC 9(8).
           05  BORP-SETTLEMENT-DATE-R REDEFINES BORP-SETTLEMENT-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-REMARKS               PIC X(120).
           05  BORP-LIEN-FLAG             PIC X.
           05  BORP-APPROVED-FLAG         PIC X.
           05  BORP-STATUS-CODE           PIC X(3).
           05  BORP-CANCELLED-FLAG        PIC X.
           05  BORP-FILLER          PIC X(25).
