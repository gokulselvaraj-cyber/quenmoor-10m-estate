      * ==================================================================
      * COPYBOOK : JOUB084E - GULF1BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB084E.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-CURRENCY-CODE         PIC X(3).
           05  JOUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUB-CREATED-TS            PIC X(26).
           05  JOUB-LINE-COUNT            PIC S9(9) COMP.
           05  JOUB-TREATY-REF            PIC X(12).
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-EFFECTIVE-DATE        PIC 9(8).
           05  JOUB-EFFECTIVE-DATE-R REDEFINES JOUB-EFFECTIVE-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-STATUS-CODE           PIC X(3).
           05  JOUB-SURVEYOR-REF          PIC X(12).
           05  JOUB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-FILLER          PIC X(30).
