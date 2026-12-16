      * ==================================================================
      * COPYBOOK : AUDP0608 - APAC1PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP0608.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(12).
           05  AUDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDP-CANCELLED-FLAG        PIC X.
           05  AUDP-COUNTRY-CODE          PIC X(2).
           05  AUDP-EXPIRY-DATE           PIC 9(8).
           05  AUDP-EXPIRY-DATE-R REDEFINES AUDP-EXPIRY-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-INSURED-NAME          PIC X(60).
           05  AUDP-CREATED-TS            PIC X(26).
           05  AUDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-STATUS-CODE           PIC X(3).
           05  AUDP-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDP-QUANTITY              PIC S9(9) COMP.
           05  AUDP-FILLER          PIC X(24).
