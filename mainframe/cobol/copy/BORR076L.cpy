      * ==================================================================
      * COPYBOOK : BORR076L - NORDIC1REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR076L.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(12).
           05  BORR-LIEN-FLAG             PIC X.
           05  BORR-EXPIRY-DATE           PIC 9(8).
           05  BORR-EXPIRY-DATE-R REDEFINES BORR-EXPIRY-DATE.
               10  BORR-YYYY  PIC 9(4).
               10  BORR-MM    PIC 99.
               10  BORR-DD    PIC 99.
           05  BORR-QUANTITY              PIC S9(9) COMP.
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-PORT-OF-LOADING       PIC X(5).
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-CURRENCY-CODE         PIC X(3).
           05  BORR-UPDATED-TS            PIC X(26).
           05  BORR-VESSEL-NAME           PIC X(40).
           05  BORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORR-FILLER          PIC X(37).
