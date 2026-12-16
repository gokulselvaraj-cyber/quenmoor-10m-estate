      * ==================================================================
      * COPYBOOK : STAS00D9 - STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS00D9.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(10).
           05  STAS-UPDATED-TS            PIC X(26).
           05  STAS-SETTLEMENT-DATE       PIC 9(8).
           05  STAS-SETTLEMENT-DATE-R REDEFINES STAS-SETTLEMENT-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAS-VESSEL-NAME           PIC X(40).
           05  STAS-INSURED-NAME          PIC X(60).
           05  STAS-VOYAGE-REF            PIC X(16).
           05  STAS-STATUS-CODE           PIC X(3).
           05  STAS-PRIORITY              PIC S9(9) COMP.
           05  STAS-CREATED-BY            PIC X(12).
           05  STAS-FILLER          PIC X(37).
