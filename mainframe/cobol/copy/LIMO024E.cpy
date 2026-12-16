      * ==================================================================
      * COPYBOOK : LIMO024E - AMER OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO024E.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(12).
           05  LIMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMO-QUANTITY              PIC S9(9) COMP.
           05  LIMO-CREATED-TS            PIC X(26).
           05  LIMO-SURVEYOR-REF          PIC X(12).
           05  LIMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMO-CARGO-CLASS           PIC X(4).
           05  LIMO-COUNTRY-CODE          PIC X(2).
           05  LIMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMO-REMARKS               PIC X(120).
           05  LIMO-FILLER          PIC X(30).
