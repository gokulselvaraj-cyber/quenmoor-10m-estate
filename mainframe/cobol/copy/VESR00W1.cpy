      * ==================================================================
      * COPYBOOK : VESR00W1 - EMEA REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR00W1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(16).
           05  VESR-CARGO-CLASS           PIC X(4).
           05  VESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESR-BROKER-REF            PIC X(14).
           05  VESR-PERIL-CODE            PIC X(4).
           05  VESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-STATUS-CODE           PIC X(3).
           05  VESR-APPROVED-FLAG         PIC X.
           05  VESR-CURRENCY-CODE         PIC X(3).
           05  VESR-FILLER          PIC X(17).
