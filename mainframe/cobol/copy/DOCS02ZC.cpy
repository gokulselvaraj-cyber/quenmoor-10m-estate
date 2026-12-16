      * ==================================================================
      * COPYBOOK : DOCS02ZC - IBERIA STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS02ZC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(16).
           05  DOCS-LINE-COUNT            PIC S9(9) COMP.
           05  DOCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCS-SURVEYOR-REF          PIC X(12).
           05  DOCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCS-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCS-PRIORITY              PIC S9(9) COMP.
           05  DOCS-CANCELLED-FLAG        PIC X.
           05  DOCS-TREATY-REF            PIC X(12).
           05  DOCS-BROKER-REF            PIC X(14).
           05  DOCS-EXPIRY-DATE           PIC 9(8).
           05  DOCS-EXPIRY-DATE-R REDEFINES DOCS-EXPIRY-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-FILLER          PIC X(16).
