      * ==================================================================
      * COPYBOOK : RECM00UK - EMEA MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM00UK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-EXPIRY-DATE           PIC 9(8).
           05  RECM-EXPIRY-DATE-R REDEFINES RECM-EXPIRY-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-CREATED-TS            PIC X(26).
           05  RECM-EFFECTIVE-DATE        PIC 9(8).
           05  RECM-EFFECTIVE-DATE-R REDEFINES RECM-EFFECTIVE-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-CURRENCY-CODE         PIC X(3).
           05  RECM-QUANTITY              PIC S9(9) COMP.
           05  RECM-FILLER          PIC X(36).
