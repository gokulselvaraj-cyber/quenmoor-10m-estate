      * ==================================================================
      * COPYBOOK : VOYS06B0 - AMER1STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS06B0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(10).
           05  VOYS-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYS-CURRENCY-CODE         PIC X(3).
           05  VOYS-LIEN-FLAG             PIC X.
           05  VOYS-INSURED-NAME          PIC X(60).
           05  VOYS-REMARKS               PIC X(120).
           05  VOYS-UPDATED-TS            PIC X(26).
           05  VOYS-APPROVED-FLAG         PIC X.
           05  VOYS-SETTLEMENT-DATE       PIC 9(8).
           05  VOYS-SETTLEMENT-DATE-R REDEFINES VOYS-SETTLEMENT-DATE.
               10  VOYS-YYYY  PIC 9(4).
               10  VOYS-MM    PIC 99.
               10  VOYS-DD    PIC 99.
           05  VOYS-FILLER          PIC X(28).
