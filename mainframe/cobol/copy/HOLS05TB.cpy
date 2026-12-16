      * ==================================================================
      * COPYBOOK : HOLS05TB - APAC1STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS05TB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(12).
           05  HOLS-TREATY-REF            PIC X(12).
           05  HOLS-CREATED-TS            PIC X(26).
           05  HOLS-CANCELLED-FLAG        PIC X.
           05  HOLS-LIEN-FLAG             PIC X.
           05  HOLS-UPDATED-TS            PIC X(26).
           05  HOLS-BROKER-REF            PIC X(14).
           05  HOLS-EFFECTIVE-DATE        PIC 9(8).
           05  HOLS-EFFECTIVE-DATE-R REDEFINES HOLS-EFFECTIVE-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLS-PORT-OF-LOADING       PIC X(5).
           05  HOLS-VESSEL-NAME           PIC X(40).
           05  HOLS-STATUS-CODE           PIC X(3).
           05  HOLS-INSURED-NAME          PIC X(60).
           05  HOLS-FILLER          PIC X(39).
