      * ==================================================================
      * COPYBOOK : BINS051G - EMEA1STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS051G.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-CONTACT-EMAIL         PIC X(80).
           05  BINS-REMARKS               PIC X(120).
           05  BINS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINS-APPROVED-FLAG         PIC X.
           05  BINS-EXPIRY-DATE           PIC 9(8).
           05  BINS-EXPIRY-DATE-R REDEFINES BINS-EXPIRY-DATE.
               10  BINS-YYYY  PIC 9(4).
               10  BINS-MM    PIC 99.
               10  BINS-DD    PIC 99.
           05  BINS-BROKER-REF            PIC X(14).
           05  BINS-CURRENCY-CODE         PIC X(3).
           05  BINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-PORT-OF-LOADING       PIC X(5).
           05  BINS-FILLER          PIC X(20).
