      * ==================================================================
      * COPYBOOK : CERR02NN - NORDIC REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR02NN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(12).
           05  CERR-EXPIRY-DATE           PIC 9(8).
           05  CERR-EXPIRY-DATE-R REDEFINES CERR-EXPIRY-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-BROKER-REF            PIC X(14).
           05  CERR-REMARKS               PIC X(120).
           05  CERR-CREATED-TS            PIC X(26).
           05  CERR-LINE-COUNT            PIC S9(9) COMP.
           05  CERR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERR-APPROVED-FLAG         PIC X.
           05  CERR-PRIORITY              PIC S9(9) COMP.
           05  CERR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERR-SETTLEMENT-DATE       PIC 9(8).
           05  CERR-SETTLEMENT-DATE-R REDEFINES CERR-SETTLEMENT-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-FILLER          PIC X(27).
