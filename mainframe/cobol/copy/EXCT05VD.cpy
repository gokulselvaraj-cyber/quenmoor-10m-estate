      * ==================================================================
      * COPYBOOK : EXCT05VD - APAC1TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT05VD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-LINE-COUNT            PIC S9(9) COMP.
           05  EXCT-EXPIRY-DATE           PIC 9(8).
           05  EXCT-EXPIRY-DATE-R REDEFINES EXCT-EXPIRY-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-FILLER          PIC X(17).
