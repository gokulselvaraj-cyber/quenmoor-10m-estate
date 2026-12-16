      * ==================================================================
      * COPYBOOK : DEPB07SX - GULF1BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB07SX.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(16).
           05  DEPB-LINE-COUNT            PIC S9(9) COMP.
           05  DEPB-VESSEL-NAME           PIC X(40).
           05  DEPB-VOYAGE-REF            PIC X(16).
           05  DEPB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPB-CARGO-CLASS           PIC X(4).
           05  DEPB-STATUS-CODE           PIC X(3).
           05  DEPB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPB-COUNTRY-CODE          PIC X(2).
           05  DEPB-CREATED-BY            PIC X(12).
           05  DEPB-SURVEYOR-REF          PIC X(12).
           05  DEPB-CREATED-TS            PIC X(26).
           05  DEPB-FILLER          PIC X(25).
