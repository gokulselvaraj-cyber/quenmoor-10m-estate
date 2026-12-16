      * ==================================================================
      * COPYBOOK : MANS00SN - EMEA STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS00SN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-PORT-OF-DISCHARGE     PIC X(5).
           05  MANS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANS-SURVEYOR-REF          PIC X(12).
           05  MANS-EFFECTIVE-DATE        PIC 9(8).
           05  MANS-EFFECTIVE-DATE-R REDEFINES MANS-EFFECTIVE-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-CREATED-BY            PIC X(12).
           05  MANS-LINE-COUNT            PIC S9(9) COMP.
           05  MANS-EXPIRY-DATE           PIC 9(8).
           05  MANS-EXPIRY-DATE-R REDEFINES MANS-EXPIRY-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANS-FILLER          PIC X(39).
