      * ==================================================================
      * COPYBOOK : ADJT031E - IBERIA TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT031E.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(16).
           05  ADJT-EFFECTIVE-DATE        PIC 9(8).
           05  ADJT-EFFECTIVE-DATE-R REDEFINES ADJT-EFFECTIVE-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-UPDATED-TS            PIC X(26).
           05  ADJT-LINE-COUNT            PIC S9(9) COMP.
           05  ADJT-LIEN-FLAG             PIC X.
           05  ADJT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJT-PERIL-CODE            PIC X(4).
           05  ADJT-CONTACT-EMAIL         PIC X(80).
           05  ADJT-PRIORITY              PIC S9(9) COMP.
           05  ADJT-CANCELLED-FLAG        PIC X.
           05  ADJT-FILLER          PIC X(18).
