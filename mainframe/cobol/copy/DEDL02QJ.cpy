      * ==================================================================
      * COPYBOOK : DEDL02QJ - NORDIC LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL02QJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(10).
           05  DEDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDL-REMARKS               PIC X(120).
           05  DEDL-VOYAGE-REF            PIC X(16).
           05  DEDL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDL-COUNTRY-CODE          PIC X(2).
           05  DEDL-CREATED-TS            PIC X(26).
           05  DEDL-INSURED-NAME          PIC X(60).
           05  DEDL-PRIORITY              PIC S9(9) COMP.
           05  DEDL-FILLER          PIC X(35).
