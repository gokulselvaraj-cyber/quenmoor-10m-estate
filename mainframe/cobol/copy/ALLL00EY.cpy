      * ==================================================================
      * COPYBOOK : ALLL00EY - LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL00EY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(12).
           05  ALLL-UPDATED-TS            PIC X(26).
           05  ALLL-BROKER-REF            PIC X(14).
           05  ALLL-QUANTITY              PIC S9(9) COMP.
           05  ALLL-CONTACT-EMAIL         PIC X(80).
           05  ALLL-LIEN-FLAG             PIC X.
           05  ALLL-EXPIRY-DATE           PIC 9(8).
           05  ALLL-EXPIRY-DATE-R REDEFINES ALLL-EXPIRY-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-VOYAGE-REF            PIC X(16).
           05  ALLL-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLL-FILLER          PIC X(26).
