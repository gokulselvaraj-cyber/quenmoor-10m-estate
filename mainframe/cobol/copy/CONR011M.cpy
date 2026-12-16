      * ==================================================================
      * COPYBOOK : CONR011M - EMEA REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR011M.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-BROKER-REF            PIC X(14).
           05  CONR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-TREATY-REF            PIC X(12).
           05  CONR-CREATED-TS            PIC X(26).
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-EXPIRY-DATE           PIC 9(8).
           05  CONR-EXPIRY-DATE-R REDEFINES CONR-EXPIRY-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-SETTLEMENT-DATE       PIC 9(8).
           05  CONR-SETTLEMENT-DATE-R REDEFINES CONR-SETTLEMENT-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-FILLER          PIC X(26).
