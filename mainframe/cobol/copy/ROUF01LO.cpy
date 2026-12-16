      * ==================================================================
      * COPYBOOK : ROUF01LO - APAC FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF01LO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(10).
           05  ROUF-CREATED-TS            PIC X(26).
           05  ROUF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-QUANTITY              PIC S9(9) COMP.
           05  ROUF-UPDATED-TS            PIC X(26).
           05  ROUF-SURVEYOR-REF          PIC X(12).
           05  ROUF-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUF-BROKER-REF            PIC X(14).
           05  ROUF-REMARKS               PIC X(120).
           05  ROUF-CARGO-CLASS           PIC X(4).
           05  ROUF-VOYAGE-REF            PIC X(16).
           05  ROUF-VESSEL-NAME           PIC X(40).
           05  ROUF-STATUS-CODE           PIC X(3).
           05  ROUF-FILLER          PIC X(28).
