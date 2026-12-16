      * ==================================================================
      * COPYBOOK : INCL04PD - LEVANT LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL04PD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(16).
           05  INCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCL-APPROVED-FLAG         PIC X.
           05  INCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCL-CONTACT-EMAIL         PIC X(80).
           05  INCL-PRIORITY              PIC S9(9) COMP.
           05  INCL-QUANTITY              PIC S9(9) COMP.
           05  INCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCL-PERIL-CODE            PIC X(4).
           05  INCL-STATUS-CODE           PIC X(3).
           05  INCL-FILLER          PIC X(17).
