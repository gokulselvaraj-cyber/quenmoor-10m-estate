      * ==================================================================
      * COPYBOOK : INSF028M - NORDIC FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF028M.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-PERIL-CODE            PIC X(4).
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-FILLER          PIC X(38).
