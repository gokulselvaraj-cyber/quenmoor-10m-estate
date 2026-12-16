      * ==================================================================
      * COPYBOOK : LINL02TI - IBERIA LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL02TI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-VOYAGE-REF            PIC X(16).
           05  LINL-APPROVED-FLAG         PIC X.
           05  LINL-CREATED-BY            PIC X(12).
           05  LINL-REMARKS               PIC X(120).
           05  LINL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINL-COUNTRY-CODE          PIC X(2).
           05  LINL-CARGO-CLASS           PIC X(4).
           05  LINL-FILLER          PIC X(22).
