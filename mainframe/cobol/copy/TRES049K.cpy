      * ==================================================================
      * COPYBOOK : TRES049K - BALTIC STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES049K.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(12).
           05  TRES-VOYAGE-REF            PIC X(16).
           05  TRES-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRES-REMARKS               PIC X(120).
           05  TRES-EFFECTIVE-DATE        PIC 9(8).
           05  TRES-EFFECTIVE-DATE-R REDEFINES TRES-EFFECTIVE-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-PORT-OF-DISCHARGE     PIC X(5).
           05  TRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRES-PERIL-CODE            PIC X(4).
           05  TRES-SURVEYOR-REF          PIC X(12).
           05  TRES-CONTACT-EMAIL         PIC X(80).
           05  TRES-UPDATED-TS            PIC X(26).
           05  TRES-FILLER          PIC X(24).
