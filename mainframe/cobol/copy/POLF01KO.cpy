      * ==================================================================
      * COPYBOOK : POLF01KO - APAC FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF01KO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(12).
           05  POLF-PORT-OF-LOADING       PIC X(5).
           05  POLF-VOYAGE-REF            PIC X(16).
           05  POLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLF-PORT-OF-DISCHARGE     PIC X(5).
           05  POLF-REMARKS               PIC X(120).
           05  POLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLF-CREATED-TS            PIC X(26).
           05  POLF-PERIL-CODE            PIC X(4).
           05  POLF-VESSEL-NAME           PIC X(40).
           05  POLF-FILLER          PIC X(16).
