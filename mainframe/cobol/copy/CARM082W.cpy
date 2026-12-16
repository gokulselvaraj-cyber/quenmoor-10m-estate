      * ==================================================================
      * COPYBOOK : CARM082W - GULF1MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM082W.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(12).
           05  CARM-EFFECTIVE-DATE        PIC 9(8).
           05  CARM-EFFECTIVE-DATE-R REDEFINES CARM-EFFECTIVE-DATE.
               10  CARM-YYYY  PIC 9(4).
               10  CARM-MM    PIC 99.
               10  CARM-DD    PIC 99.
           05  CARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARM-BROKER-REF            PIC X(14).
           05  CARM-COUNTRY-CODE          PIC X(2).
           05  CARM-PORT-OF-DISCHARGE     PIC X(5).
           05  CARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARM-LINE-COUNT            PIC S9(9) COMP.
           05  CARM-CONTACT-EMAIL         PIC X(80).
           05  CARM-CREATED-TS            PIC X(26).
           05  CARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARM-FILLER          PIC X(24).
