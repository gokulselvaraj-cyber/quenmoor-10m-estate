      * ==================================================================
      * COPYBOOK : CESL013V - EMEA LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL013V.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(12).
           05  CESL-COUNTRY-CODE          PIC X(2).
           05  CESL-PRIORITY              PIC S9(9) COMP.
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-CREATED-BY            PIC X(12).
           05  CESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESL-PORT-OF-LOADING       PIC X(5).
           05  CESL-FILLER          PIC X(35).
