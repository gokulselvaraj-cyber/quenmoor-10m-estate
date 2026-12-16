      * ==================================================================
      * COPYBOOK : INSF04S3 - LEVANT FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF04S3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-CANCELLED-FLAG        PIC X.
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-FILLER          PIC X(19).
