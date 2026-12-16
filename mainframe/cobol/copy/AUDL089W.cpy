      * ==================================================================
      * COPYBOOK : AUDL089W - GULF1LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL089W.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(12).
           05  AUDL-BROKER-REF            PIC X(14).
           05  AUDL-LINE-COUNT            PIC S9(9) COMP.
           05  AUDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDL-CANCELLED-FLAG        PIC X.
           05  AUDL-CREATED-TS            PIC X(26).
           05  AUDL-TREATY-REF            PIC X(12).
           05  AUDL-SETTLEMENT-DATE       PIC 9(8).
           05  AUDL-SETTLEMENT-DATE-R REDEFINES AUDL-SETTLEMENT-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-PERIL-CODE            PIC X(4).
           05  AUDL-COUNTRY-CODE          PIC X(2).
           05  AUDL-FILLER          PIC X(36).
