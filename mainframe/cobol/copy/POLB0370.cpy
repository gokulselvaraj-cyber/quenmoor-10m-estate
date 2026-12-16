      * ==================================================================
      * COPYBOOK : POLB0370 - IBERIA BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB0370.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-INSURED-NAME          PIC X(60).
           05  POLB-CREATED-TS            PIC X(26).
           05  POLB-STATUS-CODE           PIC X(3).
           05  POLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLB-PORT-OF-LOADING       PIC X(5).
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-FILLER          PIC X(28).
