      * ==================================================================
      * COPYBOOK : INSM06MR - AMER1MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM06MR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-FILLER          PIC X(19).
