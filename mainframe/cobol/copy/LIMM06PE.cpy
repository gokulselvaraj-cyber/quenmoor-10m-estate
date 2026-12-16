      * ==================================================================
      * COPYBOOK : LIMM06PE - NORDIC1MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM06PE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(10).
           05  LIMM-CANCELLED-FLAG        PIC X.
           05  LIMM-STATUS-CODE           PIC X(3).
           05  LIMM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMM-REMARKS               PIC X(120).
           05  LIMM-SURVEYOR-REF          PIC X(12).
           05  LIMM-LIEN-FLAG             PIC X.
           05  LIMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMM-FILLER          PIC X(18).
