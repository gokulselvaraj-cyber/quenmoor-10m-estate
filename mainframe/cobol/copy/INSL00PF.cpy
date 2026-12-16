      * ==================================================================
      * COPYBOOK : INSL00PF - EMEA LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL00PF.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-EXPIRY-DATE           PIC 9(8).
           05  INSL-EXPIRY-DATE-R REDEFINES INSL-EXPIRY-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-FILLER          PIC X(19).
