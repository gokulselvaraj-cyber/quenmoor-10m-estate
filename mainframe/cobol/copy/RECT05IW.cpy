      * ==================================================================
      * COPYBOOK : RECT05IW - EMEA1TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT05IW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECT-CARGO-CLASS           PIC X(4).
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECT-BROKER-REF            PIC X(14).
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-REMARKS               PIC X(120).
           05  RECT-VOYAGE-REF            PIC X(16).
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-UPDATED-TS            PIC X(26).
           05  RECT-FILLER          PIC X(24).
