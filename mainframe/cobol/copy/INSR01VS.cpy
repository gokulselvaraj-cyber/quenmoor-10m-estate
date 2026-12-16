      * ==================================================================
      * COPYBOOK : INSR01VS - AMER REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR01VS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-CANCELLED-FLAG        PIC X.
           05  INSR-EFFECTIVE-DATE        PIC 9(8).
           05  INSR-EFFECTIVE-DATE-R REDEFINES INSR-EFFECTIVE-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-EXPIRY-DATE           PIC 9(8).
           05  INSR-EXPIRY-DATE-R REDEFINES INSR-EXPIRY-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-LINE-COUNT            PIC S9(9) COMP.
           05  INSR-FILLER          PIC X(32).
