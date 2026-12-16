      * ==================================================================
      * COPYBOOK : SETS016R - APAC STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS016R.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-UPDATED-TS            PIC X(26).
           05  SETS-VESSEL-NAME           PIC X(40).
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-CONTACT-EMAIL         PIC X(80).
           05  SETS-COUNTRY-CODE          PIC X(2).
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-CREATED-BY            PIC X(12).
           05  SETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETS-FILLER          PIC X(19).
