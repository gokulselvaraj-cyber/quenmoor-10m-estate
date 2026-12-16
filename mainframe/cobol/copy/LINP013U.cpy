      * ==================================================================
      * COPYBOOK : LINP013U - EMEA PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP013U.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(16).
           05  LINP-BROKER-REF            PIC X(14).
           05  LINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINP-UPDATED-TS            PIC X(26).
           05  LINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINP-APPROVED-FLAG         PIC X.
           05  LINP-CREATED-BY            PIC X(12).
           05  LINP-COUNTRY-CODE          PIC X(2).
           05  LINP-CURRENCY-CODE         PIC X(3).
           05  LINP-FILLER          PIC X(34).
