      * ==================================================================
      * COPYBOOK : POLB07N0 - IBERIA1BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB07N0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(12).
           05  POLB-REMARKS               PIC X(120).
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-STATUS-CODE           PIC X(3).
           05  POLB-VOYAGE-REF            PIC X(16).
           05  POLB-COUNTRY-CODE          PIC X(2).
           05  POLB-PERIL-CODE            PIC X(4).
           05  POLB-CREATED-TS            PIC X(26).
           05  POLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLB-PORT-OF-DISCHARGE     PIC X(5).
           05  POLB-FILLER          PIC X(28).
