      * ==================================================================
      * COPYBOOK : ENDP07S5 - GULF1PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP07S5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(12).
           05  ENDP-COUNTRY-CODE          PIC X(2).
           05  ENDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDP-CREATED-BY            PIC X(12).
           05  ENDP-PERIL-CODE            PIC X(4).
           05  ENDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDP-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDP-FILLER          PIC X(21).
