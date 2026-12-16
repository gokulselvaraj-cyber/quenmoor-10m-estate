      * ==================================================================
      * COPYBOOK : PERP025J - AMER PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP025J.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(10).
           05  PERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERP-CURRENCY-CODE         PIC X(3).
           05  PERP-CONTACT-EMAIL         PIC X(80).
           05  PERP-UPDATED-TS            PIC X(26).
           05  PERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERP-LIEN-FLAG             PIC X.
           05  PERP-PRIORITY              PIC S9(9) COMP.
           05  PERP-REMARKS               PIC X(120).
           05  PERP-PORT-OF-LOADING       PIC X(5).
           05  PERP-FILLER          PIC X(23).
