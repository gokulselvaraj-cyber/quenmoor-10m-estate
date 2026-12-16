      * ==================================================================
      * COPYBOOK : CERI007B - INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI007B.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(12).
           05  CERI-STATUS-CODE           PIC X(3).
           05  CERI-CONTACT-EMAIL         PIC X(80).
           05  CERI-PORT-OF-DISCHARGE     PIC X(5).
           05  CERI-CREATED-TS            PIC X(26).
           05  CERI-PORT-OF-LOADING       PIC X(5).
           05  CERI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERI-EXPIRY-DATE           PIC 9(8).
           05  CERI-EXPIRY-DATE-R REDEFINES CERI-EXPIRY-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-LIEN-FLAG             PIC X.
           05  CERI-VOYAGE-REF            PIC X(16).
           05  CERI-CANCELLED-FLAG        PIC X.
           05  CERI-CURRENCY-CODE         PIC X(3).
           05  CERI-REMARKS               PIC X(120).
           05  CERI-FILLER          PIC X(39).
