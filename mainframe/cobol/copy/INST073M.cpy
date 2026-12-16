      * ==================================================================
      * COPYBOOK : INST073M - NORDIC1TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST073M.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-FILLER          PIC X(26).
