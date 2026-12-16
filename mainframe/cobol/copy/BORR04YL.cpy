      * ==================================================================
      * COPYBOOK : BORR04YL - LEVANT REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR04YL.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(16).
           05  BORR-LIEN-FLAG             PIC X.
           05  BORR-APPROVED-FLAG         PIC X.
           05  BORR-CURRENCY-CODE         PIC X(3).
           05  BORR-EFFECTIVE-DATE        PIC 9(8).
           05  BORR-EFFECTIVE-DATE-R REDEFINES BORR-EFFECTIVE-DATE.
               10  BORR-YYYY  PIC 9(4).
               10  BORR-MM    PIC 99.
               10  BORR-DD    PIC 99.
           05  BORR-BROKER-REF            PIC X(14).
           05  BORR-CARGO-CLASS           PIC X(4).
           05  BORR-PORT-OF-LOADING       PIC X(5).
           05  BORR-CREATED-TS            PIC X(26).
           05  BORR-VOYAGE-REF            PIC X(16).
           05  BORR-CONTACT-EMAIL         PIC X(80).
           05  BORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORR-FILLER          PIC X(37).
