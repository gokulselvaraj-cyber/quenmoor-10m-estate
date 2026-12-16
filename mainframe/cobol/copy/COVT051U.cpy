      * ==================================================================
      * COPYBOOK : COVT051U - EMEA1TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT051U.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(12).
           05  COVT-REMARKS               PIC X(120).
           05  COVT-VESSEL-NAME           PIC X(40).
           05  COVT-EXPIRY-DATE           PIC 9(8).
           05  COVT-EXPIRY-DATE-R REDEFINES COVT-EXPIRY-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-VOYAGE-REF            PIC X(16).
           05  COVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVT-CONTACT-EMAIL         PIC X(80).
           05  COVT-PORT-OF-LOADING       PIC X(5).
           05  COVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-LINE-COUNT            PIC S9(9) COMP.
           05  COVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVT-LIEN-FLAG             PIC X.
           05  COVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVT-FILLER          PIC X(34).
