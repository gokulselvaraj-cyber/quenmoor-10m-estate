      * ==================================================================
      * COPYBOOK : PAYP029S - NORDIC PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP029S.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(16).
           05  PAYP-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYP-APPROVED-FLAG         PIC X.
           05  PAYP-SETTLEMENT-DATE       PIC 9(8).
           05  PAYP-SETTLEMENT-DATE-R REDEFINES PAYP-SETTLEMENT-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-PERIL-CODE            PIC X(4).
           05  PAYP-VOYAGE-REF            PIC X(16).
           05  PAYP-TREATY-REF            PIC X(12).
           05  PAYP-SURVEYOR-REF          PIC X(12).
           05  PAYP-LIEN-FLAG             PIC X.
           05  PAYP-CURRENCY-CODE         PIC X(3).
           05  PAYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYP-FILLER          PIC X(32).
