      * ==================================================================
      * COPYBOOK : JOUF02M2 - NORDIC FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF02M2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(12).
           05  JOUF-BROKER-REF            PIC X(14).
           05  JOUF-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUF-QUANTITY              PIC S9(9) COMP.
           05  JOUF-EXPIRY-DATE           PIC 9(8).
           05  JOUF-EXPIRY-DATE-R REDEFINES JOUF-EXPIRY-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-LIEN-FLAG             PIC X.
           05  JOUF-UPDATED-TS            PIC X(26).
           05  JOUF-CURRENCY-CODE         PIC X(3).
           05  JOUF-SURVEYOR-REF          PIC X(12).
           05  JOUF-INSURED-NAME          PIC X(60).
           05  JOUF-TREATY-REF            PIC X(12).
           05  JOUF-COUNTRY-CODE          PIC X(2).
           05  JOUF-FILLER          PIC X(18).
