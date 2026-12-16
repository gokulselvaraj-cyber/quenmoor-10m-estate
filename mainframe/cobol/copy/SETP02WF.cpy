      * ==================================================================
      * COPYBOOK : SETP02WF - IBERIA PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP02WF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(10).
           05  SETP-CONTACT-EMAIL         PIC X(80).
           05  SETP-CANCELLED-FLAG        PIC X.
           05  SETP-EFFECTIVE-DATE        PIC 9(8).
           05  SETP-EFFECTIVE-DATE-R REDEFINES SETP-EFFECTIVE-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-TREATY-REF            PIC X(12).
           05  SETP-LINE-COUNT            PIC S9(9) COMP.
           05  SETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-UPDATED-TS            PIC X(26).
           05  SETP-FILLER          PIC X(31).
