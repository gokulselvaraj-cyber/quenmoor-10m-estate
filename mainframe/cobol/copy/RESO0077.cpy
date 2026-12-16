      * ==================================================================
      * COPYBOOK : RESO0077 - OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO0077.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(12).
           05  RESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESO-CONTACT-EMAIL         PIC X(80).
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-REMARKS               PIC X(120).
           05  RESO-QUANTITY              PIC S9(9) COMP.
           05  RESO-CREATED-TS            PIC X(26).
           05  RESO-CARGO-CLASS           PIC X(4).
           05  RESO-BROKER-REF            PIC X(14).
           05  RESO-VOYAGE-REF            PIC X(16).
           05  RESO-FILLER          PIC X(35).
