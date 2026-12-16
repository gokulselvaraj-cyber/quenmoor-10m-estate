      * ==================================================================
      * COPYBOOK : JOUS0402 - BALTIC STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS0402.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(10).
           05  JOUS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUS-TREATY-REF            PIC X(12).
           05  JOUS-PERIL-CODE            PIC X(4).
           05  JOUS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUS-CONTACT-EMAIL         PIC X(80).
           05  JOUS-LIEN-FLAG             PIC X.
           05  JOUS-EXPIRY-DATE           PIC 9(8).
           05  JOUS-EXPIRY-DATE-R REDEFINES JOUS-EXPIRY-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-VESSEL-NAME           PIC X(40).
           05  JOUS-FILLER          PIC X(18).
