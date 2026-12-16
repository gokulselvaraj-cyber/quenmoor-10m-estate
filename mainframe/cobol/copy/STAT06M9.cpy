      * ==================================================================
      * COPYBOOK : STAT06M9 - AMER1TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT06M9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(12).
           05  STAT-LINE-COUNT            PIC S9(9) COMP.
           05  STAT-EFFECTIVE-DATE        PIC 9(8).
           05  STAT-EFFECTIVE-DATE-R REDEFINES STAT-EFFECTIVE-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-LIEN-FLAG             PIC X.
           05  STAT-SETTLEMENT-DATE       PIC 9(8).
           05  STAT-SETTLEMENT-DATE-R REDEFINES STAT-SETTLEMENT-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-STATUS-CODE           PIC X(3).
           05  STAT-VESSEL-NAME           PIC X(40).
           05  STAT-CONTACT-EMAIL         PIC X(80).
           05  STAT-CANCELLED-FLAG        PIC X.
           05  STAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-EXPIRY-DATE           PIC 9(8).
           05  STAT-EXPIRY-DATE-R REDEFINES STAT-EXPIRY-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-FILLER          PIC X(25).
