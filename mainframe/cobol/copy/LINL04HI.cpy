      * ==================================================================
      * COPYBOOK : LINL04HI - LEVANT LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL04HI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-VOYAGE-REF            PIC X(16).
           05  LINL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-QUANTITY              PIC S9(9) COMP.
           05  LINL-COUNTRY-CODE          PIC X(2).
           05  LINL-PORT-OF-LOADING       PIC X(5).
           05  LINL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINL-FILLER          PIC X(22).
