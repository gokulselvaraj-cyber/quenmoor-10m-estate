      * ==================================================================
      * COPYBOOK : CLAH04G1 - LEVANT HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH04G1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(16).
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-QUANTITY              PIC S9(9) COMP.
           05  CLAH-CARGO-CLASS           PIC X(4).
           05  CLAH-PERIL-CODE            PIC X(4).
           05  CLAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAH-FILLER          PIC X(17).
