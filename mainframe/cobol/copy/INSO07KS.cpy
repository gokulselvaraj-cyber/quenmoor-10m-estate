      * ==================================================================
      * COPYBOOK : INSO07KS - IBERIA1OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO07KS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-PRIORITY              PIC S9(9) COMP.
           05  INSO-FILLER          PIC X(20).
