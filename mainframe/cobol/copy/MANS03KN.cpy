      * ==================================================================
      * COPYBOOK : MANS03KN - GULF STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS03KN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-REMARKS               PIC X(120).
           05  MANS-UPDATED-TS            PIC X(26).
           05  MANS-PORT-OF-DISCHARGE     PIC X(5).
           05  MANS-TREATY-REF            PIC X(12).
           05  MANS-INSURED-NAME          PIC X(60).
           05  MANS-VESSEL-NAME           PIC X(40).
           05  MANS-CURRENCY-CODE         PIC X(3).
           05  MANS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-PORT-OF-LOADING       PIC X(5).
           05  MANS-EFFECTIVE-DATE        PIC 9(8).
           05  MANS-EFFECTIVE-DATE-R REDEFINES MANS-EFFECTIVE-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-FILLER          PIC X(39).
