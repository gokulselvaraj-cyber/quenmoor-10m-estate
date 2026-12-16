      * ==================================================================
      * COPYBOOK : MANS044N - BALTIC STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS044N.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-CURRENCY-CODE         PIC X(3).
           05  MANS-COUNTRY-CODE          PIC X(2).
           05  MANS-LIEN-FLAG             PIC X.
           05  MANS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANS-INSURED-NAME          PIC X(60).
           05  MANS-VOYAGE-REF            PIC X(16).
           05  MANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-FILLER          PIC X(39).
