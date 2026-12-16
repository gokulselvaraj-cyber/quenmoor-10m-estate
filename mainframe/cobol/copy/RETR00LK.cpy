      * ==================================================================
      * COPYBOOK : RETR00LK - EMEA REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR00LK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(16).
           05  RETR-APPROVED-FLAG         PIC X.
           05  RETR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETR-CREATED-TS            PIC X(26).
           05  RETR-CURRENCY-CODE         PIC X(3).
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-UPDATED-TS            PIC X(26).
           05  RETR-REMARKS               PIC X(120).
           05  RETR-PORT-OF-LOADING       PIC X(5).
           05  RETR-STATUS-CODE           PIC X(3).
           05  RETR-EFFECTIVE-DATE        PIC 9(8).
           05  RETR-EFFECTIVE-DATE-R REDEFINES RETR-EFFECTIVE-DATE.
               10  RETR-YYYY  PIC 9(4).
               10  RETR-MM    PIC 99.
               10  RETR-DD    PIC 99.
           05  RETR-FILLER          PIC X(24).
