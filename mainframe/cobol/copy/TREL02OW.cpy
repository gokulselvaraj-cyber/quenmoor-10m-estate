      * ==================================================================
      * COPYBOOK : TREL02OW - NORDIC LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL02OW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(16).
           05  TREL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREL-LIEN-FLAG             PIC X.
           05  TREL-SETTLEMENT-DATE       PIC 9(8).
           05  TREL-SETTLEMENT-DATE-R REDEFINES TREL-SETTLEMENT-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREL-PERIL-CODE            PIC X(4).
           05  TREL-SURVEYOR-REF          PIC X(12).
           05  TREL-TREATY-REF            PIC X(12).
           05  TREL-FILLER          PIC X(24).
