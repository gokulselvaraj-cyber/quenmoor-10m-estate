      * ==================================================================
      * COPYBOOK : SLII02Q5 - NORDIC INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII02Q5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(12).
           05  SLII-VOYAGE-REF            PIC X(16).
           05  SLII-COUNTRY-CODE          PIC X(2).
           05  SLII-LINE-COUNT            PIC S9(9) COMP.
           05  SLII-INSURED-NAME          PIC X(60).
           05  SLII-CREATED-BY            PIC X(12).
           05  SLII-UPDATED-TS            PIC X(26).
           05  SLII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-STATUS-CODE           PIC X(3).
           05  SLII-QUANTITY              PIC S9(9) COMP.
           05  SLII-FILLER          PIC X(21).
