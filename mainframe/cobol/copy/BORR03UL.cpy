      * ==================================================================
      * COPYBOOK : BORR03UL - GULF REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR03UL.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(12).
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-REMARKS               PIC X(120).
           05  BORR-UPDATED-TS            PIC X(26).
           05  BORR-LIEN-FLAG             PIC X.
           05  BORR-APPROVED-FLAG         PIC X.
           05  BORR-CURRENCY-CODE         PIC X(3).
           05  BORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORR-INSURED-NAME          PIC X(60).
           05  BORR-VESSEL-NAME           PIC X(40).
           05  BORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORR-PORT-OF-DISCHARGE     PIC X(5).
           05  BORR-FILLER          PIC X(37).
