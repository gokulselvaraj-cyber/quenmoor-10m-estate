      * ==================================================================
      * COPYBOOK : INVS02TR - IBERIA STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS02TR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(16).
           05  INVS-SETTLEMENT-DATE       PIC 9(8).
           05  INVS-SETTLEMENT-DATE-R REDEFINES INVS-SETTLEMENT-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-CANCELLED-FLAG        PIC X.
           05  INVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVS-STATUS-CODE           PIC X(3).
           05  INVS-EFFECTIVE-DATE        PIC 9(8).
           05  INVS-EFFECTIVE-DATE-R REDEFINES INVS-EFFECTIVE-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-REMARKS               PIC X(120).
           05  INVS-PORT-OF-LOADING       PIC X(5).
           05  INVS-PRIORITY              PIC S9(9) COMP.
           05  INVS-TREATY-REF            PIC X(12).
           05  INVS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVS-BROKER-REF            PIC X(14).
           05  INVS-CONTACT-EMAIL         PIC X(80).
           05  INVS-FILLER          PIC X(31).
