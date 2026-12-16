      * ==================================================================
      * COPYBOOK : VESR03O1 - GULF REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR03O1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(10).
           05  VESR-BROKER-REF            PIC X(14).
           05  VESR-LINE-COUNT            PIC S9(9) COMP.
           05  VESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESR-EXPIRY-DATE           PIC 9(8).
           05  VESR-EXPIRY-DATE-R REDEFINES VESR-EXPIRY-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-TREATY-REF            PIC X(12).
           05  VESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESR-CREATED-BY            PIC X(12).
           05  VESR-PORT-OF-LOADING       PIC X(5).
           05  VESR-FILLER          PIC X(17).
