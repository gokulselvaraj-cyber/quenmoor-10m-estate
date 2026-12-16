      * ==================================================================
      * COPYBOOK : BORL04V9 - LEVANT LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL04V9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(12).
           05  BORL-LIEN-FLAG             PIC X.
           05  BORL-CANCELLED-FLAG        PIC X.
           05  BORL-CURRENCY-CODE         PIC X(3).
           05  BORL-EXPIRY-DATE           PIC 9(8).
           05  BORL-EXPIRY-DATE-R REDEFINES BORL-EXPIRY-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-UPDATED-TS            PIC X(26).
           05  BORL-LINE-COUNT            PIC S9(9) COMP.
           05  BORL-PORT-OF-LOADING       PIC X(5).
           05  BORL-COUNTRY-CODE          PIC X(2).
           05  BORL-PRIORITY              PIC S9(9) COMP.
           05  BORL-FILLER          PIC X(37).
