      * ==================================================================
      * COPYBOOK : LINM03QU - GULF MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM03QU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(10).
           05  LINM-SETTLEMENT-DATE       PIC 9(8).
           05  LINM-SETTLEMENT-DATE-R REDEFINES LINM-SETTLEMENT-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-REMARKS               PIC X(120).
           05  LINM-PRIORITY              PIC S9(9) COMP.
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINM-CREATED-TS            PIC X(26).
           05  LINM-STATUS-CODE           PIC X(3).
           05  LINM-QUANTITY              PIC S9(9) COMP.
           05  LINM-FILLER          PIC X(22).
