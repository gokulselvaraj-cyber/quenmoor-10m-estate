      * ==================================================================
      * COPYBOOK : BORS06ZX - NORDIC1STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS06ZX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(10).
           05  BORS-PERIL-CODE            PIC X(4).
           05  BORS-CANCELLED-FLAG        PIC X.
           05  BORS-BROKER-REF            PIC X(14).
           05  BORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORS-CONTACT-EMAIL         PIC X(80).
           05  BORS-APPROVED-FLAG         PIC X.
           05  BORS-PORT-OF-LOADING       PIC X(5).
           05  BORS-FILLER          PIC X(37).
