      * ==================================================================
      * COPYBOOK : JOUB07KE - IBERIA1BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB07KE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUB-CONTACT-EMAIL         PIC X(80).
           05  JOUB-CREATED-TS            PIC X(26).
           05  JOUB-SETTLEMENT-DATE       PIC 9(8).
           05  JOUB-SETTLEMENT-DATE-R REDEFINES JOUB-SETTLEMENT-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUB-SURVEYOR-REF          PIC X(12).
           05  JOUB-PERIL-CODE            PIC X(4).
           05  JOUB-EFFECTIVE-DATE        PIC 9(8).
           05  JOUB-EFFECTIVE-DATE-R REDEFINES JOUB-EFFECTIVE-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUB-PRIORITY              PIC S9(9) COMP.
           05  JOUB-FILLER          PIC X(30).
