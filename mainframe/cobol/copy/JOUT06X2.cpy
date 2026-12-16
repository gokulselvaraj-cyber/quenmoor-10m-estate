      * ==================================================================
      * COPYBOOK : JOUT06X2 - NORDIC1TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT06X2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-EFFECTIVE-DATE        PIC 9(8).
           05  JOUT-EFFECTIVE-DATE-R REDEFINES JOUT-EFFECTIVE-DATE.
               10  JOUT-YYYY  PIC 9(4).
               10  JOUT-MM    PIC 99.
               10  JOUT-DD    PIC 99.
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-INSURED-NAME          PIC X(60).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-CURRENCY-CODE         PIC X(3).
           05  JOUT-PRIORITY              PIC S9(9) COMP.
           05  JOUT-LIEN-FLAG             PIC X.
           05  JOUT-QUANTITY              PIC S9(9) COMP.
           05  JOUT-FILLER          PIC X(30).
