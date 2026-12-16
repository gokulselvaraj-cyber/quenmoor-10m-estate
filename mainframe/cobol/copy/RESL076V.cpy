      * ==================================================================
      * COPYBOOK : RESL076V - NORDIC1LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL076V.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-REMARKS               PIC X(120).
           05  RESL-BROKER-REF            PIC X(14).
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-VESSEL-NAME           PIC X(40).
           05  RESL-EFFECTIVE-DATE        PIC 9(8).
           05  RESL-EFFECTIVE-DATE-R REDEFINES RESL-EFFECTIVE-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-LIEN-FLAG             PIC X.
           05  RESL-CONTACT-EMAIL         PIC X(80).
           05  RESL-APPROVED-FLAG         PIC X.
           05  RESL-VOYAGE-REF            PIC X(16).
           05  RESL-FILLER          PIC X(23).
