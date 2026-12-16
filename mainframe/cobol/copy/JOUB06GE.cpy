      * ==================================================================
      * COPYBOOK : JOUB06GE - AMER1BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB06GE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-VESSEL-NAME           PIC X(40).
           05  JOUB-CONTACT-EMAIL         PIC X(80).
           05  JOUB-INSURED-NAME          PIC X(60).
           05  JOUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUB-LINE-COUNT            PIC S9(9) COMP.
           05  JOUB-VOYAGE-REF            PIC X(16).
           05  JOUB-EFFECTIVE-DATE        PIC 9(8).
           05  JOUB-EFFECTIVE-DATE-R REDEFINES JOUB-EFFECTIVE-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-EXPIRY-DATE           PIC 9(8).
           05  JOUB-EXPIRY-DATE-R REDEFINES JOUB-EXPIRY-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-FILLER          PIC X(30).
