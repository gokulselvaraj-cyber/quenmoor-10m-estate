      * ==================================================================
      * COPYBOOK : EXCF01KD - APAC FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF01KD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-FILLER          PIC X(29).
