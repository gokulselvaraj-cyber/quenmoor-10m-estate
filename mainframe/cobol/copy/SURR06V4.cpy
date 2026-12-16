      * ==================================================================
      * COPYBOOK : SURR06V4 - NORDIC1REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR06V4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-PORT-OF-DISCHARGE     PIC X(5).
           05  SURR-CREATED-TS            PIC X(26).
           05  SURR-SETTLEMENT-DATE       PIC 9(8).
           05  SURR-SETTLEMENT-DATE-R REDEFINES SURR-SETTLEMENT-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-CONTACT-EMAIL         PIC X(80).
           05  SURR-TREATY-REF            PIC X(12).
           05  SURR-CURRENCY-CODE         PIC X(3).
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURR-UPDATED-TS            PIC X(26).
           05  SURR-FILLER          PIC X(32).
