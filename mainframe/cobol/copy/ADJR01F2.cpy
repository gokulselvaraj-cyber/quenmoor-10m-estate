      * ==================================================================
      * COPYBOOK : ADJR01F2 - APAC REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR01F2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(12).
           05  ADJR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJR-LIEN-FLAG             PIC X.
           05  ADJR-UPDATED-TS            PIC X(26).
           05  ADJR-INSURED-NAME          PIC X(60).
           05  ADJR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJR-EXPIRY-DATE           PIC 9(8).
           05  ADJR-EXPIRY-DATE-R REDEFINES ADJR-EXPIRY-DATE.
               10  ADJR-YYYY  PIC 9(4).
               10  ADJR-MM    PIC 99.
               10  ADJR-DD    PIC 99.
           05  ADJR-VOYAGE-REF            PIC X(16).
           05  ADJR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJR-SURVEYOR-REF          PIC X(12).
           05  ADJR-CREATED-TS            PIC X(26).
           05  ADJR-PRIORITY              PIC S9(9) COMP.
           05  ADJR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJR-FILLER          PIC X(30).
