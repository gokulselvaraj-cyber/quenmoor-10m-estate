      * ==================================================================
      * COPYBOOK : RESI04TV - LEVANT INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI04TV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(16).
           05  RESI-CURRENCY-CODE         PIC X(3).
           05  RESI-BROKER-REF            PIC X(14).
           05  RESI-CREATED-TS            PIC X(26).
           05  RESI-APPROVED-FLAG         PIC X.
           05  RESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESI-CARGO-CLASS           PIC X(4).
           05  RESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESI-VESSEL-NAME           PIC X(40).
           05  RESI-FILLER          PIC X(35).
