      * ==================================================================
      * COPYBOOK : WARS031N - IBERIA STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS031N.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(12).
           05  WARS-CREATED-TS            PIC X(26).
           05  WARS-SETTLEMENT-DATE       PIC 9(8).
           05  WARS-SETTLEMENT-DATE-R REDEFINES WARS-SETTLEMENT-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-PRIORITY              PIC S9(9) COMP.
           05  WARS-CONTACT-EMAIL         PIC X(80).
           05  WARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARS-VOYAGE-REF            PIC X(16).
           05  WARS-BROKER-REF            PIC X(14).
           05  WARS-VESSEL-NAME           PIC X(40).
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-UPDATED-TS            PIC X(26).
           05  WARS-FILLER          PIC X(27).
