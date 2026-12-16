      * ==================================================================
      * COPYBOOK : RECR038N - IBERIA REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR038N.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(16).
           05  RECR-EFFECTIVE-DATE        PIC 9(8).
           05  RECR-EFFECTIVE-DATE-R REDEFINES RECR-EFFECTIVE-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-PORT-OF-DISCHARGE     PIC X(5).
           05  RECR-INSURED-NAME          PIC X(60).
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECR-SURVEYOR-REF          PIC X(12).
           05  RECR-CREATED-BY            PIC X(12).
           05  RECR-CONTACT-EMAIL         PIC X(80).
           05  RECR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECR-CURRENCY-CODE         PIC X(3).
           05  RECR-EXPIRY-DATE           PIC 9(8).
           05  RECR-EXPIRY-DATE-R REDEFINES RECR-EXPIRY-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-FILLER          PIC X(39).
