      * ==================================================================
      * COPYBOOK : COMP026U - AMER PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP026U.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(12).
           05  COMP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMP-UPDATED-TS            PIC X(26).
           05  COMP-REMARKS               PIC X(120).
           05  COMP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMP-TREATY-REF            PIC X(12).
           05  COMP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMP-CURRENCY-CODE         PIC X(3).
           05  COMP-PERIL-CODE            PIC X(4).
           05  COMP-COUNTRY-CODE          PIC X(2).
           05  COMP-FILLER          PIC X(22).
