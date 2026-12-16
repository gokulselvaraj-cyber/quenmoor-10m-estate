      * ==================================================================
      * COPYBOOK : RENM0385 - IBERIA MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM0385.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(10).
           05  RENM-SETTLEMENT-DATE       PIC 9(8).
           05  RENM-SETTLEMENT-DATE-R REDEFINES RENM-SETTLEMENT-DATE.
               10  RENM-YYYY  PIC 9(4).
               10  RENM-MM    PIC 99.
               10  RENM-DD    PIC 99.
           05  RENM-BROKER-REF            PIC X(14).
           05  RENM-LIEN-FLAG             PIC X.
           05  RENM-PERIL-CODE            PIC X(4).
           05  RENM-EXPIRY-DATE           PIC 9(8).
           05  RENM-EXPIRY-DATE-R REDEFINES RENM-EXPIRY-DATE.
               10  RENM-YYYY  PIC 9(4).
               10  RENM-MM    PIC 99.
               10  RENM-DD    PIC 99.
           05  RENM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-APPROVED-FLAG         PIC X.
           05  RENM-VESSEL-NAME           PIC X(40).
           05  RENM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-VOYAGE-REF            PIC X(16).
           05  RENM-FILLER          PIC X(21).
