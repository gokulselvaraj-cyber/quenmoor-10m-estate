      * ==================================================================
      * COPYBOOK : MANS06WN - NORDIC1STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS06WN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-EFFECTIVE-DATE        PIC 9(8).
           05  MANS-EFFECTIVE-DATE-R REDEFINES MANS-EFFECTIVE-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-VESSEL-NAME           PIC X(40).
           05  MANS-UPDATED-TS            PIC X(26).
           05  MANS-CANCELLED-FLAG        PIC X.
           05  MANS-LINE-COUNT            PIC S9(9) COMP.
           05  MANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-SETTLEMENT-DATE       PIC 9(8).
           05  MANS-SETTLEMENT-DATE-R REDEFINES MANS-SETTLEMENT-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-FILLER          PIC X(39).
