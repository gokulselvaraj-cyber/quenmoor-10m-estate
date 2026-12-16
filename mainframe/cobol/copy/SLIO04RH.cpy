      * ==================================================================
      * COPYBOOK : SLIO04RH - LEVANT OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO04RH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(16).
           05  SLIO-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIO-CREATED-BY            PIC X(12).
           05  SLIO-REMARKS               PIC X(120).
           05  SLIO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIO-PORT-OF-LOADING       PIC X(5).
           05  SLIO-CARGO-CLASS           PIC X(4).
           05  SLIO-SURVEYOR-REF          PIC X(12).
           05  SLIO-LIEN-FLAG             PIC X.
           05  SLIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIO-CONTACT-EMAIL         PIC X(80).
           05  SLIO-LINE-COUNT            PIC S9(9) COMP.
           05  SLIO-FILLER          PIC X(21).
