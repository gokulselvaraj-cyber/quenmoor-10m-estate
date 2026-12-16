      * ==================================================================
      * COPYBOOK : INVS00LR - EMEA STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS00LR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(12).
           05  INVS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVS-PORT-OF-DISCHARGE     PIC X(5).
           05  INVS-BROKER-REF            PIC X(14).
           05  INVS-EXPIRY-DATE           PIC 9(8).
           05  INVS-EXPIRY-DATE-R REDEFINES INVS-EXPIRY-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-STATUS-CODE           PIC X(3).
           05  INVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVS-UPDATED-TS            PIC X(26).
           05  INVS-LIEN-FLAG             PIC X.
           05  INVS-CANCELLED-FLAG        PIC X.
           05  INVS-FILLER          PIC X(31).
