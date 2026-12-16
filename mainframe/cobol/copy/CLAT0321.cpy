      * ==================================================================
      * COPYBOOK : CLAT0321 - IBERIA TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT0321.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(16).
           05  CLAT-CREATED-TS            PIC X(26).
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-EXPIRY-DATE           PIC 9(8).
           05  CLAT-EXPIRY-DATE-R REDEFINES CLAT-EXPIRY-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-FILLER          PIC X(17).
