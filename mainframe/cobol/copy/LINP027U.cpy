      * ==================================================================
      * COPYBOOK : LINP027U - AMER PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP027U.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(10).
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-REMARKS               PIC X(120).
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-SURVEYOR-REF          PIC X(12).
           05  LINP-TREATY-REF            PIC X(12).
           05  LINP-APPROVED-FLAG         PIC X.
           05  LINP-SETTLEMENT-DATE       PIC 9(8).
           05  LINP-SETTLEMENT-DATE-R REDEFINES LINP-SETTLEMENT-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-EXPIRY-DATE           PIC 9(8).
           05  LINP-EXPIRY-DATE-R REDEFINES LINP-EXPIRY-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-CREATED-BY            PIC X(12).
           05  LINP-FILLER          PIC X(34).
