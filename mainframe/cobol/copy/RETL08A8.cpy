      * ==================================================================
      * COPYBOOK : RETL08A8 - GULF1LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL08A8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(16).
           05  RETL-PORT-OF-LOADING       PIC X(5).
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETL-EFFECTIVE-DATE        PIC 9(8).
           05  RETL-EFFECTIVE-DATE-R REDEFINES RETL-EFFECTIVE-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-STATUS-CODE           PIC X(3).
           05  RETL-REMARKS               PIC X(120).
           05  RETL-TREATY-REF            PIC X(12).
           05  RETL-INSURED-NAME          PIC X(60).
           05  RETL-COUNTRY-CODE          PIC X(2).
           05  RETL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETL-LIEN-FLAG             PIC X.
           05  RETL-FILLER          PIC X(24).
