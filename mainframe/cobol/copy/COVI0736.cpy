      * ==================================================================
      * COPYBOOK : COVI0736 - NORDIC1INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI0736.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(16).
           05  COVI-TREATY-REF            PIC X(12).
           05  COVI-INSURED-NAME          PIC X(60).
           05  COVI-VOYAGE-REF            PIC X(16).
           05  COVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVI-CANCELLED-FLAG        PIC X.
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-COUNTRY-CODE          PIC X(2).
           05  COVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVI-EXPIRY-DATE           PIC 9(8).
           05  COVI-EXPIRY-DATE-R REDEFINES COVI-EXPIRY-DATE.
               10  COVI-YYYY  PIC 9(4).
               10  COVI-MM    PIC 99.
               10  COVI-DD    PIC 99.
           05  COVI-PORT-OF-LOADING       PIC X(5).
           05  COVI-BROKER-REF            PIC X(14).
           05  COVI-FILLER          PIC X(34).
