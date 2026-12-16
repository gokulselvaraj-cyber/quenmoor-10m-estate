      * ==================================================================
      * COPYBOOK : STAS00X9 - EMEA STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS00X9.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(16).
           05  STAS-CREATED-BY            PIC X(12).
           05  STAS-PRIORITY              PIC S9(9) COMP.
           05  STAS-CANCELLED-FLAG        PIC X.
           05  STAS-LINE-COUNT            PIC S9(9) COMP.
           05  STAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAS-EFFECTIVE-DATE        PIC 9(8).
           05  STAS-EFFECTIVE-DATE-R REDEFINES STAS-EFFECTIVE-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-STATUS-CODE           PIC X(3).
           05  STAS-UPDATED-TS            PIC X(26).
           05  STAS-FILLER          PIC X(37).
