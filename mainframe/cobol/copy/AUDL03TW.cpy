      * ==================================================================
      * COPYBOOK : AUDL03TW - GULF LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL03TW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(12).
           05  AUDL-EXPIRY-DATE           PIC 9(8).
           05  AUDL-EXPIRY-DATE-R REDEFINES AUDL-EXPIRY-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-CREATED-BY            PIC X(12).
           05  AUDL-INSURED-NAME          PIC X(60).
           05  AUDL-UPDATED-TS            PIC X(26).
           05  AUDL-APPROVED-FLAG         PIC X.
           05  AUDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDL-PORT-OF-LOADING       PIC X(5).
           05  AUDL-FILLER          PIC X(36).
