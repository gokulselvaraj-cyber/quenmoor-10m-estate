      * ==================================================================
      * COPYBOOK : RETL06M8 - AMER1LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL06M8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(12).
           05  RETL-REMARKS               PIC X(120).
           05  RETL-CREATED-BY            PIC X(12).
           05  RETL-TREATY-REF            PIC X(12).
           05  RETL-BROKER-REF            PIC X(14).
           05  RETL-SURVEYOR-REF          PIC X(12).
           05  RETL-EFFECTIVE-DATE        PIC 9(8).
           05  RETL-EFFECTIVE-DATE-R REDEFINES RETL-EFFECTIVE-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-SETTLEMENT-DATE       PIC 9(8).
           05  RETL-SETTLEMENT-DATE-R REDEFINES RETL-SETTLEMENT-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-PERIL-CODE            PIC X(4).
           05  RETL-LIEN-FLAG             PIC X.
           05  RETL-FILLER          PIC X(24).
