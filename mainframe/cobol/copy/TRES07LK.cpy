      * ==================================================================
      * COPYBOOK : TRES07LK - IBERIA1STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES07LK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(10).
           05  TRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRES-APPROVED-FLAG         PIC X.
           05  TRES-PORT-OF-LOADING       PIC X(5).
           05  TRES-VOYAGE-REF            PIC X(16).
           05  TRES-REMARKS               PIC X(120).
           05  TRES-INSURED-NAME          PIC X(60).
           05  TRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TRES-LINE-COUNT            PIC S9(9) COMP.
           05  TRES-PERIL-CODE            PIC X(4).
           05  TRES-UPDATED-TS            PIC X(26).
           05  TRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-FILLER          PIC X(24).
