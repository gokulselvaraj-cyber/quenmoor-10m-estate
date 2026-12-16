      * ==================================================================
      * COPYBOOK : INVS07TR - GULF1STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS07TR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(12).
           05  INVS-PORT-OF-DISCHARGE     PIC X(5).
           05  INVS-VOYAGE-REF            PIC X(16).
           05  INVS-PORT-OF-LOADING       PIC X(5).
           05  INVS-LINE-COUNT            PIC S9(9) COMP.
           05  INVS-QUANTITY              PIC S9(9) COMP.
           05  INVS-BROKER-REF            PIC X(14).
           05  INVS-EXPIRY-DATE           PIC 9(8).
           05  INVS-EXPIRY-DATE-R REDEFINES INVS-EXPIRY-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-SETTLEMENT-DATE       PIC 9(8).
           05  INVS-SETTLEMENT-DATE-R REDEFINES INVS-SETTLEMENT-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-FILLER          PIC X(31).
