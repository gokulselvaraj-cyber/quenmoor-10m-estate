      * ==================================================================
      * COPYBOOK : CLAH0641 - AMER1HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH0641.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAH-CONTACT-EMAIL         PIC X(80).
           05  CLAH-QUANTITY              PIC S9(9) COMP.
           05  CLAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-INSURED-NAME          PIC X(60).
           05  CLAH-CANCELLED-FLAG        PIC X.
           05  CLAH-EFFECTIVE-DATE        PIC 9(8).
           05  CLAH-EFFECTIVE-DATE-R REDEFINES CLAH-EFFECTIVE-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-EXPIRY-DATE           PIC 9(8).
           05  CLAH-EXPIRY-DATE-R REDEFINES CLAH-EXPIRY-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-LINE-COUNT            PIC S9(9) COMP.
           05  CLAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAH-FILLER          PIC X(17).
