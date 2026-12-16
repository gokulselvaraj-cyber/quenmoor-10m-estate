      * ==================================================================
      * COPYBOOK : RATC00E4 - CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC00E4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(16).
           05  RATC-CREATED-TS            PIC X(26).
           05  RATC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATC-CARGO-CLASS           PIC X(4).
           05  RATC-TREATY-REF            PIC X(12).
           05  RATC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATC-INSURED-NAME          PIC X(60).
           05  RATC-COUNTRY-CODE          PIC X(2).
           05  RATC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATC-FILLER          PIC X(20).
