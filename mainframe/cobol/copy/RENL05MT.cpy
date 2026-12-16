      * ==================================================================
      * COPYBOOK : RENL05MT - APAC1LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL05MT.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(16).
           05  RENL-REMARKS               PIC X(120).
           05  RENL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENL-BROKER-REF            PIC X(14).
           05  RENL-CREATED-TS            PIC X(26).
           05  RENL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENL-PRIORITY              PIC S9(9) COMP.
           05  RENL-EXPIRY-DATE           PIC 9(8).
           05  RENL-EXPIRY-DATE-R REDEFINES RENL-EXPIRY-DATE.
               10  RENL-YYYY  PIC 9(4).
               10  RENL-MM    PIC 99.
               10  RENL-DD    PIC 99.
           05  RENL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENL-VOYAGE-REF            PIC X(16).
           05  RENL-CREATED-BY            PIC X(12).
           05  RENL-FILLER          PIC X(21).
