      * ==================================================================
      * COPYBOOK : AUDL061W - APAC1LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL061W.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(16).
           05  AUDL-PORT-OF-LOADING       PIC X(5).
           05  AUDL-EXPIRY-DATE           PIC 9(8).
           05  AUDL-EXPIRY-DATE-R REDEFINES AUDL-EXPIRY-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-VOYAGE-REF            PIC X(16).
           05  AUDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDL-CANCELLED-FLAG        PIC X.
           05  AUDL-TREATY-REF            PIC X(12).
           05  AUDL-CREATED-TS            PIC X(26).
           05  AUDL-APPROVED-FLAG         PIC X.
           05  AUDL-CREATED-BY            PIC X(12).
           05  AUDL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDL-FILLER          PIC X(36).
