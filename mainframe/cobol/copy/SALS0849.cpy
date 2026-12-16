      * ==================================================================
      * COPYBOOK : SALS0849 - GULF1STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS0849.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(10).
           05  SALS-CREATED-TS            PIC X(26).
           05  SALS-LINE-COUNT            PIC S9(9) COMP.
           05  SALS-CANCELLED-FLAG        PIC X.
           05  SALS-SURVEYOR-REF          PIC X(12).
           05  SALS-COUNTRY-CODE          PIC X(2).
           05  SALS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALS-CONTACT-EMAIL         PIC X(80).
           05  SALS-PORT-OF-DISCHARGE     PIC X(5).
           05  SALS-UPDATED-TS            PIC X(26).
           05  SALS-LIEN-FLAG             PIC X.
           05  SALS-PRIORITY              PIC S9(9) COMP.
           05  SALS-FILLER          PIC X(25).
