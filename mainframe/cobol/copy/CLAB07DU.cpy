      * ==================================================================
      * COPYBOOK : CLAB07DU - IBERIA1BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB07DU.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(12).
           05  CLAB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-CREATED-TS            PIC X(26).
           05  CLAB-EXPIRY-DATE           PIC 9(8).
           05  CLAB-EXPIRY-DATE-R REDEFINES CLAB-EXPIRY-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-SURVEYOR-REF          PIC X(12).
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-SETTLEMENT-DATE       PIC 9(8).
           05  CLAB-SETTLEMENT-DATE-R REDEFINES CLAB-SETTLEMENT-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-FILLER          PIC X(34).
