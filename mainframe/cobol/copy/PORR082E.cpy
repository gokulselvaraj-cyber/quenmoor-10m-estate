      * ==================================================================
      * COPYBOOK : PORR082E - GULF1REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR082E.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(12).
           05  PORR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-SURVEYOR-REF          PIC X(12).
           05  PORR-UPDATED-TS            PIC X(26).
           05  PORR-TREATY-REF            PIC X(12).
           05  PORR-CREATED-TS            PIC X(26).
           05  PORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORR-CONTACT-EMAIL         PIC X(80).
           05  PORR-CURRENCY-CODE         PIC X(3).
           05  PORR-EXPIRY-DATE           PIC 9(8).
           05  PORR-EXPIRY-DATE-R REDEFINES PORR-EXPIRY-DATE.
               10  PORR-YYYY  PIC 9(4).
               10  PORR-MM    PIC 99.
               10  PORR-DD    PIC 99.
           05  PORR-FILLER          PIC X(30).
