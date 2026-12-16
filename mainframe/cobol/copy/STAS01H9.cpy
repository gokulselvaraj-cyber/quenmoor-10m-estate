      * ==================================================================
      * COPYBOOK : STAS01H9 - APAC STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS01H9.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(16).
           05  STAS-PORT-OF-DISCHARGE     PIC X(5).
           05  STAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAS-VOYAGE-REF            PIC X(16).
           05  STAS-CONTACT-EMAIL         PIC X(80).
           05  STAS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAS-TREATY-REF            PIC X(12).
           05  STAS-CURRENCY-CODE         PIC X(3).
           05  STAS-SETTLEMENT-DATE       PIC 9(8).
           05  STAS-SETTLEMENT-DATE-R REDEFINES STAS-SETTLEMENT-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-APPROVED-FLAG         PIC X.
           05  STAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAS-FILLER          PIC X(37).
