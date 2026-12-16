      * ==================================================================
      * COPYBOOK : SURR02F4 - NORDIC REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR02F4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(10).
           05  SURR-PORT-OF-DISCHARGE     PIC X(5).
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-CARGO-CLASS           PIC X(4).
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-BROKER-REF            PIC X(14).
           05  SURR-QUANTITY              PIC S9(9) COMP.
           05  SURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURR-REMARKS               PIC X(120).
           05  SURR-APPROVED-FLAG         PIC X.
           05  SURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
