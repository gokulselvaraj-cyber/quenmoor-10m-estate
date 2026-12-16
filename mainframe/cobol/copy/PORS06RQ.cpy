      * ==================================================================
      * COPYBOOK : PORS06RQ - NORDIC1STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS06RQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(12).
           05  PORS-EFFECTIVE-DATE        PIC 9(8).
           05  PORS-EFFECTIVE-DATE-R REDEFINES PORS-EFFECTIVE-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-UPDATED-TS            PIC X(26).
           05  PORS-CARGO-CLASS           PIC X(4).
           05  PORS-PORT-OF-DISCHARGE     PIC X(5).
           05  PORS-CONTACT-EMAIL         PIC X(80).
           05  PORS-CANCELLED-FLAG        PIC X.
           05  PORS-APPROVED-FLAG         PIC X.
           05  PORS-FILLER          PIC X(30).
