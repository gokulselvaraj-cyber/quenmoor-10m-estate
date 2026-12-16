      * ==================================================================
      * COPYBOOK : EXCP004R - PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP004R.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCP-APPROVED-FLAG         PIC X.
           05  EXCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCP-CONTACT-EMAIL         PIC X(80).
           05  EXCP-STATUS-CODE           PIC X(3).
           05  EXCP-CREATED-TS            PIC X(26).
           05  EXCP-EFFECTIVE-DATE        PIC 9(8).
           05  EXCP-EFFECTIVE-DATE-R REDEFINES EXCP-EFFECTIVE-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-INSURED-NAME          PIC X(60).
           05  EXCP-SETTLEMENT-DATE       PIC 9(8).
           05  EXCP-SETTLEMENT-DATE-R REDEFINES EXCP-SETTLEMENT-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-LIEN-FLAG             PIC X.
           05  EXCP-FILLER          PIC X(19).
