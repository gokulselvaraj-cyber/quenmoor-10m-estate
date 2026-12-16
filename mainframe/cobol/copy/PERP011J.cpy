      * ==================================================================
      * COPYBOOK : PERP011J - EMEA PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP011J.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(10).
           05  PERP-PORT-OF-DISCHARGE     PIC X(5).
           05  PERP-CURRENCY-CODE         PIC X(3).
           05  PERP-SETTLEMENT-DATE       PIC 9(8).
           05  PERP-SETTLEMENT-DATE-R REDEFINES PERP-SETTLEMENT-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-BROKER-REF            PIC X(14).
           05  PERP-VESSEL-NAME           PIC X(40).
           05  PERP-SURVEYOR-REF          PIC X(12).
           05  PERP-CREATED-BY            PIC X(12).
           05  PERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERP-EFFECTIVE-DATE        PIC 9(8).
           05  PERP-EFFECTIVE-DATE-R REDEFINES PERP-EFFECTIVE-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-FILLER          PIC X(23).
