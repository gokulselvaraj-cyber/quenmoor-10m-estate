      * ==================================================================
      * COPYBOOK : TREL03SW - GULF LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL03SW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(12).
           05  TREL-QUANTITY              PIC S9(9) COMP.
           05  TREL-SETTLEMENT-DATE       PIC 9(8).
           05  TREL-SETTLEMENT-DATE-R REDEFINES TREL-SETTLEMENT-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-CANCELLED-FLAG        PIC X.
           05  TREL-CONTACT-EMAIL         PIC X(80).
           05  TREL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREL-STATUS-CODE           PIC X(3).
           05  TREL-COUNTRY-CODE          PIC X(2).
           05  TREL-LINE-COUNT            PIC S9(9) COMP.
           05  TREL-TREATY-REF            PIC X(12).
           05  TREL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREL-FILLER          PIC X(24).
