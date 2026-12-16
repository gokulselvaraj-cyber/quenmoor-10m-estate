      * ==================================================================
      * COPYBOOK : BORT03SX - GULF TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT03SX.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(12).
           05  BORT-CURRENCY-CODE         PIC X(3).
           05  BORT-BROKER-REF            PIC X(14).
           05  BORT-TREATY-REF            PIC X(12).
           05  BORT-EXPIRY-DATE           PIC 9(8).
           05  BORT-EXPIRY-DATE-R REDEFINES BORT-EXPIRY-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-CONTACT-EMAIL         PIC X(80).
           05  BORT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORT-PERIL-CODE            PIC X(4).
           05  BORT-VOYAGE-REF            PIC X(16).
           05  BORT-QUANTITY              PIC S9(9) COMP.
           05  BORT-PORT-OF-LOADING       PIC X(5).
           05  BORT-APPROVED-FLAG         PIC X.
           05  BORT-FILLER          PIC X(25).
