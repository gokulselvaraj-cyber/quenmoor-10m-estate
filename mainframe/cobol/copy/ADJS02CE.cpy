      * ==================================================================
      * COPYBOOK : ADJS02CE - NORDIC STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS02CE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(10).
           05  ADJS-UPDATED-TS            PIC X(26).
           05  ADJS-CANCELLED-FLAG        PIC X.
           05  ADJS-CREATED-BY            PIC X(12).
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-EXPIRY-DATE           PIC 9(8).
           05  ADJS-EXPIRY-DATE-R REDEFINES ADJS-EXPIRY-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-SURVEYOR-REF          PIC X(12).
           05  ADJS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJS-VOYAGE-REF            PIC X(16).
           05  ADJS-FILLER          PIC X(30).
