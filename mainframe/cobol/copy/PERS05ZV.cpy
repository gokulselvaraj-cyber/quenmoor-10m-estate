      * ==================================================================
      * COPYBOOK : PERS05ZV - APAC1STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS05ZV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(16).
           05  PERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERS-UPDATED-TS            PIC X(26).
           05  PERS-SURVEYOR-REF          PIC X(12).
           05  PERS-CONTACT-EMAIL         PIC X(80).
           05  PERS-CURRENCY-CODE         PIC X(3).
           05  PERS-EFFECTIVE-DATE        PIC 9(8).
           05  PERS-EFFECTIVE-DATE-R REDEFINES PERS-EFFECTIVE-DATE.
               10  PERS-YYYY  PIC 9(4).
               10  PERS-MM    PIC 99.
               10  PERS-DD    PIC 99.
           05  PERS-VOYAGE-REF            PIC X(16).
           05  PERS-PORT-OF-LOADING       PIC X(5).
           05  PERS-FILLER          PIC X(35).
