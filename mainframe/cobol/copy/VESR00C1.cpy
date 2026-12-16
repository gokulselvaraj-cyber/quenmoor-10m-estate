      * ==================================================================
      * COPYBOOK : VESR00C1 - REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR00C1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(12).
           05  VESR-UPDATED-TS            PIC X(26).
           05  VESR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESR-COUNTRY-CODE          PIC X(2).
           05  VESR-BROKER-REF            PIC X(14).
           05  VESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-TREATY-REF            PIC X(12).
           05  VESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESR-CREATED-TS            PIC X(26).
           05  VESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESR-CREATED-BY            PIC X(12).
           05  VESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-FILLER          PIC X(17).
