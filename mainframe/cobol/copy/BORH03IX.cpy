      * ==================================================================
      * COPYBOOK : BORH03IX - GULF HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH03IX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(10).
           05  BORH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORH-LIEN-FLAG             PIC X.
           05  BORH-CREATED-BY            PIC X(12).
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-TREATY-REF            PIC X(12).
           05  BORH-LINE-COUNT            PIC S9(9) COMP.
           05  BORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORH-EXPIRY-DATE           PIC 9(8).
           05  BORH-EXPIRY-DATE-R REDEFINES BORH-EXPIRY-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-FILLER          PIC X(25).
