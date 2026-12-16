      * ==================================================================
      * COPYBOOK : INST0564 - EMEA1TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST0564.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-PRIORITY              PIC S9(9) COMP.
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-CREATED-TS            PIC X(26).
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-BROKER-REF            PIC X(14).
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-FILLER          PIC X(20).
