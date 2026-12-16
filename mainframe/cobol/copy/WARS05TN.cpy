      * ==================================================================
      * COPYBOOK : WARS05TN - APAC1STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS05TN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARS-VOYAGE-REF            PIC X(16).
           05  WARS-CREATED-BY            PIC X(12).
           05  WARS-UPDATED-TS            PIC X(26).
           05  WARS-CURRENCY-CODE         PIC X(3).
           05  WARS-APPROVED-FLAG         PIC X.
           05  WARS-FILLER          PIC X(27).
