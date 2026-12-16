      * ==================================================================
      * COPYBOOK : RATI00J4 - INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI00J4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(12).
           05  RATI-CONTACT-EMAIL         PIC X(80).
           05  RATI-SETTLEMENT-DATE       PIC 9(8).
           05  RATI-SETTLEMENT-DATE-R REDEFINES RATI-SETTLEMENT-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-PRIORITY              PIC S9(9) COMP.
           05  RATI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATI-CANCELLED-FLAG        PIC X.
           05  RATI-APPROVED-FLAG         PIC X.
           05  RATI-INSURED-NAME          PIC X(60).
           05  RATI-PERIL-CODE            PIC X(4).
           05  RATI-PORT-OF-LOADING       PIC X(5).
           05  RATI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATI-BROKER-REF            PIC X(14).
           05  RATI-UPDATED-TS            PIC X(26).
           05  RATI-FILLER          PIC X(32).
