      * ==================================================================
      * COPYBOOK : SURR04N4 - LEVANT REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR04N4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(12).
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-PORT-OF-LOADING       PIC X(5).
           05  SURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-PORT-OF-DISCHARGE     PIC X(5).
           05  SURR-CANCELLED-FLAG        PIC X.
           05  SURR-VOYAGE-REF            PIC X(16).
           05  SURR-TREATY-REF            PIC X(12).
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-INSURED-NAME          PIC X(60).
           05  SURR-CURRENCY-CODE         PIC X(3).
           05  SURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
