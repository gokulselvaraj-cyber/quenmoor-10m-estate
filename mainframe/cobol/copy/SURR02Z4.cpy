      * ==================================================================
      * COPYBOOK : SURR02Z4 - IBERIA REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR02Z4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-STATUS-CODE           PIC X(3).
           05  SURR-REMARKS               PIC X(120).
           05  SURR-VOYAGE-REF            PIC X(16).
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-BROKER-REF            PIC X(14).
           05  SURR-CANCELLED-FLAG        PIC X.
           05  SURR-LINE-COUNT            PIC S9(9) COMP.
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-SETTLEMENT-DATE       PIC 9(8).
           05  SURR-SETTLEMENT-DATE-R REDEFINES SURR-SETTLEMENT-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURR-PORT-OF-LOADING       PIC X(5).
           05  SURR-FILLER          PIC X(32).
