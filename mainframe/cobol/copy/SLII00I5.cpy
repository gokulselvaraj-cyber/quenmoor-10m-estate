      * ==================================================================
      * COPYBOOK : SLII00I5 - INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII00I5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(10).
           05  SLII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-PORT-OF-DISCHARGE     PIC X(5).
           05  SLII-COUNTRY-CODE          PIC X(2).
           05  SLII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLII-INSURED-NAME          PIC X(60).
           05  SLII-CONTACT-EMAIL         PIC X(80).
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-APPROVED-FLAG         PIC X.
           05  SLII-FILLER          PIC X(21).
