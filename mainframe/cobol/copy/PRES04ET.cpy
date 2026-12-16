      * ==================================================================
      * COPYBOOK : PRES04ET - BALTIC STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES04ET.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(16).
           05  PRES-COUNTRY-CODE          PIC X(2).
           05  PRES-BROKER-REF            PIC X(14).
           05  PRES-PRIORITY              PIC S9(9) COMP.
           05  PRES-SURVEYOR-REF          PIC X(12).
           05  PRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRES-PORT-OF-LOADING       PIC X(5).
           05  PRES-CREATED-TS            PIC X(26).
           05  PRES-CONTACT-EMAIL         PIC X(80).
           05  PRES-CANCELLED-FLAG        PIC X.
           05  PRES-EXPIRY-DATE           PIC 9(8).
           05  PRES-EXPIRY-DATE-R REDEFINES PRES-EXPIRY-DATE.
               10  PRES-YYYY  PIC 9(4).
               10  PRES-MM    PIC 99.
               10  PRES-DD    PIC 99.
           05  PRES-EFFECTIVE-DATE        PIC 9(8).
           05  PRES-EFFECTIVE-DATE-R REDEFINES PRES-EFFECTIVE-DATE.
               10  PRES-YYYY  PIC 9(4).
               10  PRES-MM    PIC 99.
               10  PRES-DD    PIC 99.
           05  PRES-FILLER          PIC X(21).
