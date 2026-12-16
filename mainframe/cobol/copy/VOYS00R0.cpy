      * ==================================================================
      * COPYBOOK : VOYS00R0 - EMEA STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS00R0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(10).
           05  VOYS-UPDATED-TS            PIC X(26).
           05  VOYS-COUNTRY-CODE          PIC X(2).
           05  VOYS-VESSEL-NAME           PIC X(40).
           05  VOYS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYS-VOYAGE-REF            PIC X(16).
           05  VOYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYS-CREATED-TS            PIC X(26).
           05  VOYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYS-EFFECTIVE-DATE        PIC 9(8).
           05  VOYS-EFFECTIVE-DATE-R REDEFINES VOYS-EFFECTIVE-DATE.
               10  VOYS-YYYY  PIC 9(4).
               10  VOYS-MM    PIC 99.
               10  VOYS-DD    PIC 99.
           05  VOYS-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYS-FILLER          PIC X(28).
