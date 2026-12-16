      * ==================================================================
      * COPYBOOK : ALLL02MY - NORDIC LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL02MY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(12).
           05  ALLL-TREATY-REF            PIC X(12).
           05  ALLL-SETTLEMENT-DATE       PIC 9(8).
           05  ALLL-SETTLEMENT-DATE-R REDEFINES ALLL-SETTLEMENT-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-CREATED-TS            PIC X(26).
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-LIEN-FLAG             PIC X.
           05  ALLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLL-VOYAGE-REF            PIC X(16).
           05  ALLL-APPROVED-FLAG         PIC X.
           05  ALLL-CANCELLED-FLAG        PIC X.
           05  ALLL-UPDATED-TS            PIC X(26).
           05  ALLL-CREATED-BY            PIC X(12).
           05  ALLL-FILLER          PIC X(26).
