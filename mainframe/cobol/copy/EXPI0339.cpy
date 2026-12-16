      * ==================================================================
      * COPYBOOK : EXPI0339 - IBERIA INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI0339.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(16).
           05  EXPI-LIEN-FLAG             PIC X.
           05  EXPI-PERIL-CODE            PIC X(4).
           05  EXPI-PORT-OF-LOADING       PIC X(5).
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPI-INSURED-NAME          PIC X(60).
           05  EXPI-BROKER-REF            PIC X(14).
           05  EXPI-APPROVED-FLAG         PIC X.
           05  EXPI-FILLER          PIC X(37).
