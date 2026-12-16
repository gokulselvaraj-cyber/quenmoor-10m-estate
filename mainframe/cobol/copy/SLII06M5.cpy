      * ==================================================================
      * COPYBOOK : SLII06M5 - AMER1INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII06M5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(16).
           05  SLII-EXPIRY-DATE           PIC 9(8).
           05  SLII-EXPIRY-DATE-R REDEFINES SLII-EXPIRY-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-PORT-OF-DISCHARGE     PIC X(5).
           05  SLII-CONTACT-EMAIL         PIC X(80).
           05  SLII-VOYAGE-REF            PIC X(16).
           05  SLII-PRIORITY              PIC S9(9) COMP.
           05  SLII-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLII-COUNTRY-CODE          PIC X(2).
           05  SLII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLII-CREATED-BY            PIC X(12).
           05  SLII-SURVEYOR-REF          PIC X(12).
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLII-FILLER          PIC X(21).
