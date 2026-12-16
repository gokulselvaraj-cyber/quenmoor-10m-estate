      * ==================================================================
      * COPYBOOK : CLAO0816 - GULF1OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO0816.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAO-TREATY-REF            PIC X(12).
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-EFFECTIVE-DATE        PIC 9(8).
           05  CLAO-EFFECTIVE-DATE-R REDEFINES CLAO-EFFECTIVE-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-EXPIRY-DATE           PIC 9(8).
           05  CLAO-EXPIRY-DATE-R REDEFINES CLAO-EXPIRY-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-LINE-COUNT            PIC S9(9) COMP.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-FILLER          PIC X(34).
