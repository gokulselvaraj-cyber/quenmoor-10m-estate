      * ==================================================================
      * COPYBOOK : VOYB05ZC - APAC1BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB05ZC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(16).
           05  VOYB-REMARKS               PIC X(120).
           05  VOYB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYB-CANCELLED-FLAG        PIC X.
           05  VOYB-APPROVED-FLAG         PIC X.
           05  VOYB-EFFECTIVE-DATE        PIC 9(8).
           05  VOYB-EFFECTIVE-DATE-R REDEFINES VOYB-EFFECTIVE-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYB-QUANTITY              PIC S9(9) COMP.
           05  VOYB-LINE-COUNT            PIC S9(9) COMP.
           05  VOYB-TREATY-REF            PIC X(12).
           05  VOYB-LIEN-FLAG             PIC X.
           05  VOYB-FILLER          PIC X(16).
