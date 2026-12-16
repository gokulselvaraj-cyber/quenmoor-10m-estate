      * ==================================================================
      * COPYBOOK : LINP04ZU - LEVANT PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP04ZU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(16).
           05  LINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-INSURED-NAME          PIC X(60).
           05  LINP-VESSEL-NAME           PIC X(40).
           05  LINP-REMARKS               PIC X(120).
           05  LINP-VOYAGE-REF            PIC X(16).
           05  LINP-EFFECTIVE-DATE        PIC 9(8).
           05  LINP-EFFECTIVE-DATE-R REDEFINES LINP-EFFECTIVE-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-CANCELLED-FLAG        PIC X.
           05  LINP-PERIL-CODE            PIC X(4).
           05  LINP-FILLER          PIC X(34).
