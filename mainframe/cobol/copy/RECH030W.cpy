      * ==================================================================
      * COPYBOOK : RECH030W - IBERIA HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH030W.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-REMARKS               PIC X(120).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-EFFECTIVE-DATE        PIC 9(8).
           05  RECH-EFFECTIVE-DATE-R REDEFINES RECH-EFFECTIVE-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-CONTACT-EMAIL         PIC X(80).
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECH-FILLER          PIC X(24).
