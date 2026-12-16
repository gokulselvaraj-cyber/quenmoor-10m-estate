      * ==================================================================
      * COPYBOOK : POLS07YO - GULF1STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS07YO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(12).
           05  POLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLS-CREATED-BY            PIC X(12).
           05  POLS-VESSEL-NAME           PIC X(40).
           05  POLS-INSURED-NAME          PIC X(60).
           05  POLS-CURRENCY-CODE         PIC X(3).
           05  POLS-TREATY-REF            PIC X(12).
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-PORT-OF-LOADING       PIC X(5).
           05  POLS-QUANTITY              PIC S9(9) COMP.
           05  POLS-REMARKS               PIC X(120).
           05  POLS-PORT-OF-DISCHARGE     PIC X(5).
           05  POLS-FILLER          PIC X(16).
