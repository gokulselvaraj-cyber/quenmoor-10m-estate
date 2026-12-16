      * ==================================================================
      * COPYBOOK : QUOF06HE - AMER1FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF06HE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(10).
           05  QUOF-VESSEL-NAME           PIC X(40).
           05  QUOF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOF-CANCELLED-FLAG        PIC X.
           05  QUOF-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOF-PORT-OF-LOADING       PIC X(5).
           05  QUOF-STATUS-CODE           PIC X(3).
           05  QUOF-EFFECTIVE-DATE        PIC 9(8).
           05  QUOF-EFFECTIVE-DATE-R REDEFINES QUOF-EFFECTIVE-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-CREATED-TS            PIC X(26).
           05  QUOF-REMARKS               PIC X(120).
           05  QUOF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOF-LIEN-FLAG             PIC X.
           05  QUOF-TREATY-REF            PIC X(12).
           05  QUOF-FILLER          PIC X(18).
