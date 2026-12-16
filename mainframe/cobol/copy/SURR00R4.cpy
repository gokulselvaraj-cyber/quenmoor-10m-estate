      * ==================================================================
      * COPYBOOK : SURR00R4 - EMEA REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR00R4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-STATUS-CODE           PIC X(3).
           05  SURR-APPROVED-FLAG         PIC X.
           05  SURR-PORT-OF-DISCHARGE     PIC X(5).
           05  SURR-TREATY-REF            PIC X(12).
           05  SURR-REMARKS               PIC X(120).
           05  SURR-UPDATED-TS            PIC X(26).
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
