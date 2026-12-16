      * ==================================================================
      * COPYBOOK : DEDH00U7 - EMEA HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH00U7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-PRIORITY              PIC S9(9) COMP.
           05  DEDH-EXPIRY-DATE           PIC 9(8).
           05  DEDH-EXPIRY-DATE-R REDEFINES DEDH-EXPIRY-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-CONTACT-EMAIL         PIC X(80).
           05  DEDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-VOYAGE-REF            PIC X(16).
           05  DEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDH-FILLER          PIC X(23).
