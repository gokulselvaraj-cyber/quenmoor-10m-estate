      * ==================================================================
      * COPYBOOK : QUOM03W2 - BALTIC MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM03W2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(12).
           05  QUOM-REMARKS               PIC X(120).
           05  QUOM-COUNTRY-CODE          PIC X(2).
           05  QUOM-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOM-CARGO-CLASS           PIC X(4).
           05  QUOM-CONTACT-EMAIL         PIC X(80).
           05  QUOM-VESSEL-NAME           PIC X(40).
           05  QUOM-TREATY-REF            PIC X(12).
           05  QUOM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOM-LIEN-FLAG             PIC X.
           05  QUOM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOM-PORT-OF-LOADING       PIC X(5).
           05  QUOM-FILLER          PIC X(18).
