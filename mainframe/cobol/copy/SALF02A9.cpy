      * ==================================================================
      * COPYBOOK : SALF02A9 - NORDIC FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF02A9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-PORT-OF-LOADING       PIC X(5).
           05  SALF-CREATED-TS            PIC X(26).
           05  SALF-APPROVED-FLAG         PIC X.
           05  SALF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALF-PERIL-CODE            PIC X(4).
           05  SALF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALF-COUNTRY-CODE          PIC X(2).
           05  SALF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALF-CREATED-BY            PIC X(12).
           05  SALF-CONTACT-EMAIL         PIC X(80).
           05  SALF-FILLER          PIC X(25).
