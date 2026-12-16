      * ==================================================================
      * COPYBOOK : INST0424 - BALTIC TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST0424.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-LIEN-FLAG             PIC X.
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-FILLER          PIC X(20).
