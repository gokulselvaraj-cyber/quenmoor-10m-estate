      * ==================================================================
      * COPYBOOK : RETH04PW - LEVANT HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH04PW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(12).
           05  RETH-VESSEL-NAME           PIC X(40).
           05  RETH-REMARKS               PIC X(120).
           05  RETH-CREATED-TS            PIC X(26).
           05  RETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETH-LIEN-FLAG             PIC X.
           05  RETH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-TREATY-REF            PIC X(12).
           05  RETH-CANCELLED-FLAG        PIC X.
           05  RETH-FILLER          PIC X(36).
