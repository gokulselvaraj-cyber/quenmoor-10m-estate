      * ==================================================================
      * COPYBOOK : SLIC0215 - AMER CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC0215.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(16).
           05  SLIC-CREATED-BY            PIC X(12).
           05  SLIC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIC-PORT-OF-LOADING       PIC X(5).
           05  SLIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIC-SURVEYOR-REF          PIC X(12).
           05  SLIC-QUANTITY              PIC S9(9) COMP.
           05  SLIC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIC-VOYAGE-REF            PIC X(16).
           05  SLIC-CREATED-TS            PIC X(26).
           05  SLIC-VESSEL-NAME           PIC X(40).
           05  SLIC-COUNTRY-CODE          PIC X(2).
           05  SLIC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIC-FILLER          PIC X(33).
