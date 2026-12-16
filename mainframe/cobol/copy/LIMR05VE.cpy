      * ==================================================================
      * COPYBOOK : LIMR05VE - APAC1REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR05VE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-CONTACT-EMAIL         PIC X(80).
           05  LIMR-CREATED-TS            PIC X(26).
           05  LIMR-COUNTRY-CODE          PIC X(2).
           05  LIMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMR-LINE-COUNT            PIC S9(9) COMP.
           05  LIMR-LIEN-FLAG             PIC X.
           05  LIMR-FILLER          PIC X(18).
