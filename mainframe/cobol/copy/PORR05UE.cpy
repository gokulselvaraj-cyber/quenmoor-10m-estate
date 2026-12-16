      * ==================================================================
      * COPYBOOK : PORR05UE - APAC1REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR05UE.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(16).
           05  PORR-CREATED-BY            PIC X(12).
           05  PORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORR-REMARKS               PIC X(120).
           05  PORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORR-PRIORITY              PIC S9(9) COMP.
           05  PORR-SURVEYOR-REF          PIC X(12).
           05  PORR-STATUS-CODE           PIC X(3).
           05  PORR-CANCELLED-FLAG        PIC X.
           05  PORR-CURRENCY-CODE         PIC X(3).
           05  PORR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORR-EXPIRY-DATE           PIC 9(8).
           05  PORR-EXPIRY-DATE-R REDEFINES PORR-EXPIRY-DATE.
               10  PORR-YYYY  PIC 9(4).
               10  PORR-MM    PIC 99.
               10  PORR-DD    PIC 99.
           05  PORR-FILLER          PIC X(30).
