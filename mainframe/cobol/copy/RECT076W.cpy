      * ==================================================================
      * COPYBOOK : RECT076W - NORDIC1TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT076W.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-APPROVED-FLAG         PIC X.
           05  RECT-LIEN-FLAG             PIC X.
           05  RECT-PORT-OF-LOADING       PIC X(5).
           05  RECT-EXPIRY-DATE           PIC 9(8).
           05  RECT-EXPIRY-DATE-R REDEFINES RECT-EXPIRY-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-CONTACT-EMAIL         PIC X(80).
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(24).
