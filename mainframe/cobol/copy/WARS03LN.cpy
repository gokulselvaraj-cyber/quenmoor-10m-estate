      * ==================================================================
      * COPYBOOK : WARS03LN - GULF STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS03LN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-TREATY-REF            PIC X(12).
           05  WARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARS-CANCELLED-FLAG        PIC X.
           05  WARS-LINE-COUNT            PIC S9(9) COMP.
           05  WARS-LIEN-FLAG             PIC X.
           05  WARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARS-EXPIRY-DATE           PIC 9(8).
           05  WARS-EXPIRY-DATE-R REDEFINES WARS-EXPIRY-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-REMARKS               PIC X(120).
           05  WARS-CURRENCY-CODE         PIC X(3).
           05  WARS-FILLER          PIC X(27).
