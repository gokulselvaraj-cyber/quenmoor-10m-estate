      * ==================================================================
      * COPYBOOK : RENR04M5 - LEVANT REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR04M5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(12).
           05  RENR-SETTLEMENT-DATE       PIC 9(8).
           05  RENR-SETTLEMENT-DATE-R REDEFINES RENR-SETTLEMENT-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENR-VESSEL-NAME           PIC X(40).
           05  RENR-LIEN-FLAG             PIC X.
           05  RENR-PORT-OF-LOADING       PIC X(5).
           05  RENR-PORT-OF-DISCHARGE     PIC X(5).
           05  RENR-TREATY-REF            PIC X(12).
           05  RENR-STATUS-CODE           PIC X(3).
           05  RENR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENR-PRIORITY              PIC S9(9) COMP.
           05  RENR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENR-APPROVED-FLAG         PIC X.
           05  RENR-FILLER          PIC X(21).
