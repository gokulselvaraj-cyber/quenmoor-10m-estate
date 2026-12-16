      * ==================================================================
      * COPYBOOK : BORS07JX - IBERIA1STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS07JX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(16).
           05  BORS-LINE-COUNT            PIC S9(9) COMP.
           05  BORS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-BROKER-REF            PIC X(14).
           05  BORS-UPDATED-TS            PIC X(26).
           05  BORS-SETTLEMENT-DATE       PIC 9(8).
           05  BORS-SETTLEMENT-DATE-R REDEFINES BORS-SETTLEMENT-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-VOYAGE-REF            PIC X(16).
           05  BORS-PORT-OF-LOADING       PIC X(5).
           05  BORS-SURVEYOR-REF          PIC X(12).
           05  BORS-FILLER          PIC X(37).
