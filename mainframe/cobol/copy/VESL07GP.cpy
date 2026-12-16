      * ==================================================================
      * COPYBOOK : VESL07GP - IBERIA1LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL07GP.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(12).
           05  VESL-BROKER-REF            PIC X(14).
           05  VESL-STATUS-CODE           PIC X(3).
           05  VESL-CREATED-TS            PIC X(26).
           05  VESL-QUANTITY              PIC S9(9) COMP.
           05  VESL-TREATY-REF            PIC X(12).
           05  VESL-VOYAGE-REF            PIC X(16).
           05  VESL-COUNTRY-CODE          PIC X(2).
           05  VESL-PORT-OF-DISCHARGE     PIC X(5).
           05  VESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESL-PORT-OF-LOADING       PIC X(5).
           05  VESL-REMARKS               PIC X(120).
           05  VESL-EXPIRY-DATE           PIC 9(8).
           05  VESL-EXPIRY-DATE-R REDEFINES VESL-EXPIRY-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-FILLER          PIC X(17).
