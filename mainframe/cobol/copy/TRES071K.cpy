      * ==================================================================
      * COPYBOOK : TRES071K - NORDIC1STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES071K.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(12).
           05  TRES-PERIL-CODE            PIC X(4).
           05  TRES-INSURED-NAME          PIC X(60).
           05  TRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-EXPIRY-DATE           PIC 9(8).
           05  TRES-EXPIRY-DATE-R REDEFINES TRES-EXPIRY-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-UPDATED-TS            PIC X(26).
           05  TRES-CANCELLED-FLAG        PIC X.
           05  TRES-SURVEYOR-REF          PIC X(12).
           05  TRES-FILLER          PIC X(24).
