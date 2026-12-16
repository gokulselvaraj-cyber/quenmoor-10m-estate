      * ==================================================================
      * COPYBOOK : ACCI045M - BALTIC INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI045M.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(10).
           05  ACCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCI-PERIL-CODE            PIC X(4).
           05  ACCI-CURRENCY-CODE         PIC X(3).
           05  ACCI-APPROVED-FLAG         PIC X.
           05  ACCI-PRIORITY              PIC S9(9) COMP.
           05  ACCI-COUNTRY-CODE          PIC X(2).
           05  ACCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCI-LINE-COUNT            PIC S9(9) COMP.
           05  ACCI-FILLER          PIC X(26).
