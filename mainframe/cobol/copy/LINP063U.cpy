      * ==================================================================
      * COPYBOOK : LINP063U - APAC1PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP063U.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(10).
           05  LINP-EXPIRY-DATE           PIC 9(8).
           05  LINP-EXPIRY-DATE-R REDEFINES LINP-EXPIRY-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-CREATED-BY            PIC X(12).
           05  LINP-INSURED-NAME          PIC X(60).
           05  LINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-PRIORITY              PIC S9(9) COMP.
           05  LINP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINP-VESSEL-NAME           PIC X(40).
           05  LINP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINP-FILLER          PIC X(34).
