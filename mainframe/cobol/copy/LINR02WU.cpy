      * ==================================================================
      * COPYBOOK : LINR02WU - IBERIA REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR02WU.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(10).
           05  LINR-EXPIRY-DATE           PIC 9(8).
           05  LINR-EXPIRY-DATE-R REDEFINES LINR-EXPIRY-DATE.
               10  LINR-YYYY  PIC 9(4).
               10  LINR-MM    PIC 99.
               10  LINR-DD    PIC 99.
           05  LINR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINR-PORT-OF-LOADING       PIC X(5).
           05  LINR-SURVEYOR-REF          PIC X(12).
           05  LINR-CONTACT-EMAIL         PIC X(80).
           05  LINR-VOYAGE-REF            PIC X(16).
           05  LINR-CREATED-TS            PIC X(26).
           05  LINR-PORT-OF-DISCHARGE     PIC X(5).
           05  LINR-FILLER          PIC X(22).
