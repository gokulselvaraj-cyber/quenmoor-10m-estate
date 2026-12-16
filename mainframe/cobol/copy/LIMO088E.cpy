      * ==================================================================
      * COPYBOOK : LIMO088E - GULF1OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO088E.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(12).
           05  LIMO-BROKER-REF            PIC X(14).
           05  LIMO-SURVEYOR-REF          PIC X(12).
           05  LIMO-TREATY-REF            PIC X(12).
           05  LIMO-PERIL-CODE            PIC X(4).
           05  LIMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMO-SETTLEMENT-DATE       PIC 9(8).
           05  LIMO-SETTLEMENT-DATE-R REDEFINES LIMO-SETTLEMENT-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-FILLER          PIC X(30).
