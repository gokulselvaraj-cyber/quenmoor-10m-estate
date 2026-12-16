      * ==================================================================
      * COPYBOOK : QUOL03IQ - GULF LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL03IQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(12).
           05  QUOL-CREATED-TS            PIC X(26).
           05  QUOL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOL-PORT-OF-LOADING       PIC X(5).
           05  QUOL-REMARKS               PIC X(120).
           05  QUOL-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOL-SETTLEMENT-DATE       PIC 9(8).
           05  QUOL-SETTLEMENT-DATE-R REDEFINES QUOL-SETTLEMENT-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-CURRENCY-CODE         PIC X(3).
           05  QUOL-CONTACT-EMAIL         PIC X(80).
           05  QUOL-FILLER          PIC X(18).
