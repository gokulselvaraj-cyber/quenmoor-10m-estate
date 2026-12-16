      * ==================================================================
      * COPYBOOK : ALLL072Y - NORDIC1LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL072Y.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(12).
           05  ALLL-PORT-OF-LOADING       PIC X(5).
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-CREATED-BY            PIC X(12).
           05  ALLL-LIEN-FLAG             PIC X.
           05  ALLL-LINE-COUNT            PIC S9(9) COMP.
           05  ALLL-CANCELLED-FLAG        PIC X.
           05  ALLL-INSURED-NAME          PIC X(60).
           05  ALLL-EFFECTIVE-DATE        PIC 9(8).
           05  ALLL-EFFECTIVE-DATE-R REDEFINES ALLL-EFFECTIVE-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-FILLER          PIC X(26).
