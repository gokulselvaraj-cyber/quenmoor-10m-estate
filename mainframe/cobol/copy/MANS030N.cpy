      * ==================================================================
      * COPYBOOK : MANS030N - IBERIA STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS030N.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(10).
           05  MANS-CREATED-TS            PIC X(26).
           05  MANS-INSURED-NAME          PIC X(60).
           05  MANS-CURRENCY-CODE         PIC X(3).
           05  MANS-UPDATED-TS            PIC X(26).
           05  MANS-VESSEL-NAME           PIC X(40).
           05  MANS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-APPROVED-FLAG         PIC X.
           05  MANS-FILLER          PIC X(39).
