      * ==================================================================
      * COPYBOOK : RESC04OV - LEVANT CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC04OV.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(16).
           05  RESC-VOYAGE-REF            PIC X(16).
           05  RESC-CREATED-BY            PIC X(12).
           05  RESC-PERIL-CODE            PIC X(4).
           05  RESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESC-APPROVED-FLAG         PIC X.
           05  RESC-SURVEYOR-REF          PIC X(12).
           05  RESC-QUANTITY              PIC S9(9) COMP.
           05  RESC-FILLER          PIC X(23).
