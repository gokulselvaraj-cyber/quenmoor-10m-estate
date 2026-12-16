      * ==================================================================
      * COPYBOOK : INSL035Y - IBERIA LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL035Y.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-REMARKS               PIC X(120).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-FILLER          PIC X(38).
