      * ==================================================================
      * COPYBOOK : SALO05NX - APAC1OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO05NX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(10).
           05  SALO-CREATED-BY            PIC X(12).
           05  SALO-CONTACT-EMAIL         PIC X(80).
           05  SALO-REMARKS               PIC X(120).
           05  SALO-COUNTRY-CODE          PIC X(2).
           05  SALO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-VESSEL-NAME           PIC X(40).
           05  SALO-PORT-OF-DISCHARGE     PIC X(5).
           05  SALO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALO-SURVEYOR-REF          PIC X(12).
           05  SALO-FILLER          PIC X(37).
