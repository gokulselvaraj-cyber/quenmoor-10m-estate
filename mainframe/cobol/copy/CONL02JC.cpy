      * ==================================================================
      * COPYBOOK : CONL02JC - NORDIC LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL02JC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(10).
           05  CONL-REMARKS               PIC X(120).
           05  CONL-CONTACT-EMAIL         PIC X(80).
           05  CONL-VESSEL-NAME           PIC X(40).
           05  CONL-PERIL-CODE            PIC X(4).
           05  CONL-APPROVED-FLAG         PIC X.
           05  CONL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONL-CURRENCY-CODE         PIC X(3).
           05  CONL-CREATED-BY            PIC X(12).
           05  CONL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONL-PRIORITY              PIC S9(9) COMP.
           05  CONL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONL-FILLER          PIC X(16).
