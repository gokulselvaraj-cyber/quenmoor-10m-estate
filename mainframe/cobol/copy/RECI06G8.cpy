      * ==================================================================
      * COPYBOOK : RECI06G8 - AMER1INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI06G8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(16).
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-PORT-OF-LOADING       PIC X(5).
           05  RECI-QUANTITY              PIC S9(9) COMP.
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-EFFECTIVE-DATE        PIC 9(8).
           05  RECI-EFFECTIVE-DATE-R REDEFINES RECI-EFFECTIVE-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-FILLER          PIC X(24).
