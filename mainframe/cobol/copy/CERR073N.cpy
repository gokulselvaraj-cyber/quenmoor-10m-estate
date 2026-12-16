      * ==================================================================
      * COPYBOOK : CERR073N - NORDIC1REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR073N.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(16).
           05  CERR-STATUS-CODE           PIC X(3).
           05  CERR-APPROVED-FLAG         PIC X.
           05  CERR-CREATED-BY            PIC X(12).
           05  CERR-VOYAGE-REF            PIC X(16).
           05  CERR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERR-INSURED-NAME          PIC X(60).
           05  CERR-CANCELLED-FLAG        PIC X.
           05  CERR-CREATED-TS            PIC X(26).
           05  CERR-EXPIRY-DATE           PIC 9(8).
           05  CERR-EXPIRY-DATE-R REDEFINES CERR-EXPIRY-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERR-TREATY-REF            PIC X(12).
           05  CERR-BROKER-REF            PIC X(14).
           05  CERR-FILLER          PIC X(27).
