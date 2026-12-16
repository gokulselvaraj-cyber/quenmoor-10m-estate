      * ==================================================================
      * COPYBOOK : RETT06NW - AMER1TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT06NW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(10).
           05  RETT-CURRENCY-CODE         PIC X(3).
           05  RETT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETT-REMARKS               PIC X(120).
           05  RETT-CREATED-TS            PIC X(26).
           05  RETT-SURVEYOR-REF          PIC X(12).
           05  RETT-APPROVED-FLAG         PIC X.
           05  RETT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-CARGO-CLASS           PIC X(4).
           05  RETT-FILLER          PIC X(36).
