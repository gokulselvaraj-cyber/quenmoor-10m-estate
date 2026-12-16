      * ==================================================================
      * COPYBOOK : CLAB049D - BALTIC BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB049D.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-APPROVED-FLAG         PIC X.
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAB-PRIORITY              PIC S9(9) COMP.
           05  CLAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-VESSEL-NAME           PIC X(40).
           05  CLAB-FILLER          PIC X(17).
