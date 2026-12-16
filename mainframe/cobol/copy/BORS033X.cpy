      * ==================================================================
      * COPYBOOK : BORS033X - IBERIA STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS033X.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(10).
           05  BORS-UPDATED-TS            PIC X(26).
           05  BORS-PRIORITY              PIC S9(9) COMP.
           05  BORS-LINE-COUNT            PIC S9(9) COMP.
           05  BORS-CONTACT-EMAIL         PIC X(80).
           05  BORS-INSURED-NAME          PIC X(60).
           05  BORS-CREATED-TS            PIC X(26).
           05  BORS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORS-LIEN-FLAG             PIC X.
           05  BORS-VOYAGE-REF            PIC X(16).
           05  BORS-PORT-OF-DISCHARGE     PIC X(5).
           05  BORS-FILLER          PIC X(37).
