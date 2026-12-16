      * ==================================================================
      * COPYBOOK : SALI05AL - EMEA1INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI05AL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(10).
           05  SALI-CONTACT-EMAIL         PIC X(80).
           05  SALI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALI-LIEN-FLAG             PIC X.
           05  SALI-CURRENCY-CODE         PIC X(3).
           05  SALI-EFFECTIVE-DATE        PIC 9(8).
           05  SALI-EFFECTIVE-DATE-R REDEFINES SALI-EFFECTIVE-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALI-LINE-COUNT            PIC S9(9) COMP.
           05  SALI-FILLER          PIC X(37).
