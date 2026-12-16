      * ==================================================================
      * COPYBOOK : CLAC01YU - AMER CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC01YU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-LINE-COUNT            PIC S9(9) COMP.
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-COUNTRY-CODE          PIC X(2).
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-FILLER          PIC X(22).
