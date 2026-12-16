      * ==================================================================
      * COPYBOOK : SLIS04ZT - LEVANT STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS04ZT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(10).
           05  SLIS-SETTLEMENT-DATE       PIC 9(8).
           05  SLIS-SETTLEMENT-DATE-R REDEFINES SLIS-SETTLEMENT-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIS-TREATY-REF            PIC X(12).
           05  SLIS-LIEN-FLAG             PIC X.
           05  SLIS-CONTACT-EMAIL         PIC X(80).
           05  SLIS-CREATED-TS            PIC X(26).
           05  SLIS-QUANTITY              PIC S9(9) COMP.
           05  SLIS-UPDATED-TS            PIC X(26).
           05  SLIS-CARGO-CLASS           PIC X(4).
           05  SLIS-BROKER-REF            PIC X(14).
           05  SLIS-FILLER          PIC X(33).
