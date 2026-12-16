      * ==================================================================
      * COPYBOOK : RENB06VT - NORDIC1BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB06VT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(10).
           05  RENB-PORT-OF-LOADING       PIC X(5).
           05  RENB-CURRENCY-CODE         PIC X(3).
           05  RENB-SETTLEMENT-DATE       PIC 9(8).
           05  RENB-SETTLEMENT-DATE-R REDEFINES RENB-SETTLEMENT-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-VESSEL-NAME           PIC X(40).
           05  RENB-REMARKS               PIC X(120).
           05  RENB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENB-FILLER          PIC X(33).
