      * ==================================================================
      * COPYBOOK : EXPP086L - GULF1PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP086L.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(12).
           05  EXPP-CREATED-BY            PIC X(12).
           05  EXPP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPP-PERIL-CODE            PIC X(4).
           05  EXPP-REMARKS               PIC X(120).
           05  EXPP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPP-QUANTITY              PIC S9(9) COMP.
           05  EXPP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPP-VOYAGE-REF            PIC X(16).
           05  EXPP-FILLER          PIC X(37).
