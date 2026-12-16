      * ==================================================================
      * COPYBOOK : VESM03E1 - GULF MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM03E1.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(10).
           05  VESM-LIEN-FLAG             PIC X.
           05  VESM-VOYAGE-REF            PIC X(16).
           05  VESM-INSURED-NAME          PIC X(60).
           05  VESM-STATUS-CODE           PIC X(3).
           05  VESM-CANCELLED-FLAG        PIC X.
           05  VESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESM-BROKER-REF            PIC X(14).
           05  VESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESM-PORT-OF-LOADING       PIC X(5).
           05  VESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESM-FILLER          PIC X(17).
