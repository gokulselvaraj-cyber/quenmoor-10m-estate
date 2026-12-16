      * ==================================================================
      * COPYBOOK : CERF026Z - AMER FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF026Z.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-CREATED-BY            PIC X(12).
           05  CERF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERF-BROKER-REF            PIC X(14).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-CARGO-CLASS           PIC X(4).
           05  CERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERF-CURRENCY-CODE         PIC X(3).
           05  CERF-CREATED-TS            PIC X(26).
           05  CERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERF-SURVEYOR-REF          PIC X(12).
           05  CERF-FILLER          PIC X(27).
