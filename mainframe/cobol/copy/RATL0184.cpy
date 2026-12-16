      * ==================================================================
      * COPYBOOK : RATL0184 - APAC LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL0184.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(16).
           05  RATL-BROKER-REF            PIC X(14).
           05  RATL-PERIL-CODE            PIC X(4).
           05  RATL-SURVEYOR-REF          PIC X(12).
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-INSURED-NAME          PIC X(60).
           05  RATL-SETTLEMENT-DATE       PIC 9(8).
           05  RATL-SETTLEMENT-DATE-R REDEFINES RATL-SETTLEMENT-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-FILLER          PIC X(20).
