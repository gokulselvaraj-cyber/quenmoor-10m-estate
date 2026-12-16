      * ==================================================================
      * COPYBOOK : SETL06U3 - NORDIC1LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL06U3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(12).
           05  SETL-CONTACT-EMAIL         PIC X(80).
           05  SETL-REMARKS               PIC X(120).
           05  SETL-LIEN-FLAG             PIC X.
           05  SETL-SETTLEMENT-DATE       PIC 9(8).
           05  SETL-SETTLEMENT-DATE-R REDEFINES SETL-SETTLEMENT-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-STATUS-CODE           PIC X(3).
           05  SETL-APPROVED-FLAG         PIC X.
           05  SETL-PERIL-CODE            PIC X(4).
           05  SETL-LINE-COUNT            PIC S9(9) COMP.
           05  SETL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETL-VESSEL-NAME           PIC X(40).
           05  SETL-FILLER          PIC X(19).
