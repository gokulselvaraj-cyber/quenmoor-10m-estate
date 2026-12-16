      * ==================================================================
      * COPYBOOK : TREB00LW - EMEA BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB00LW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(12).
           05  TREB-LIEN-FLAG             PIC X.
           05  TREB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREB-CREATED-TS            PIC X(26).
           05  TREB-VESSEL-NAME           PIC X(40).
           05  TREB-REMARKS               PIC X(120).
           05  TREB-EFFECTIVE-DATE        PIC 9(8).
           05  TREB-EFFECTIVE-DATE-R REDEFINES TREB-EFFECTIVE-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-CANCELLED-FLAG        PIC X.
           05  TREB-PORT-OF-DISCHARGE     PIC X(5).
           05  TREB-COUNTRY-CODE          PIC X(2).
           05  TREB-FILLER          PIC X(36).
