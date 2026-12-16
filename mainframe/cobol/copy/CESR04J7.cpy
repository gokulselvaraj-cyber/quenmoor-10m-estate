      * ==================================================================
      * COPYBOOK : CESR04J7 - LEVANT REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR04J7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(12).
           05  CESR-CARGO-CLASS           PIC X(4).
           05  CESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESR-EXPIRY-DATE           PIC 9(8).
           05  CESR-EXPIRY-DATE-R REDEFINES CESR-EXPIRY-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-VOYAGE-REF            PIC X(16).
           05  CESR-APPROVED-FLAG         PIC X.
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-VESSEL-NAME           PIC X(40).
           05  CESR-FILLER          PIC X(35).
