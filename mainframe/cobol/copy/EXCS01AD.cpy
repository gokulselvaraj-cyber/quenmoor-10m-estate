      * ==================================================================
      * COPYBOOK : EXCS01AD - APAC STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS01AD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-CURRENCY-CODE         PIC X(3).
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-CONTACT-EMAIL         PIC X(80).
           05  EXCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-SETTLEMENT-DATE       PIC 9(8).
           05  EXCS-SETTLEMENT-DATE-R REDEFINES EXCS-SETTLEMENT-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-VOYAGE-REF            PIC X(16).
           05  EXCS-UPDATED-TS            PIC X(26).
           05  EXCS-FILLER          PIC X(29).
