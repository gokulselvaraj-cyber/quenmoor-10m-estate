      * ==================================================================
      * COPYBOOK : RECF03VZ - GULF FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF03VZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-PRIORITY              PIC S9(9) COMP.
           05  RECF-UPDATED-TS            PIC X(26).
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-REMARKS               PIC X(120).
           05  RECF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-FILLER          PIC X(39).
