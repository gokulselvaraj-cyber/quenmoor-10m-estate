      * ==================================================================
      * COPYBOOK : DEPP07M9 - IBERIA1PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP07M9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(16).
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPP-CREATED-BY            PIC X(12).
           05  DEPP-VESSEL-NAME           PIC X(40).
           05  DEPP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPP-LIEN-FLAG             PIC X.
           05  DEPP-CANCELLED-FLAG        PIC X.
           05  DEPP-PRIORITY              PIC S9(9) COMP.
           05  DEPP-FILLER          PIC X(25).
