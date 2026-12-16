      * ==================================================================
      * COPYBOOK : BINB01DS - APAC BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB01DS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-QUANTITY              PIC S9(9) COMP.
           05  BINB-LINE-COUNT            PIC S9(9) COMP.
           05  BINB-CONTACT-EMAIL         PIC X(80).
           05  BINB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-EFFECTIVE-DATE        PIC 9(8).
           05  BINB-EFFECTIVE-DATE-R REDEFINES BINB-EFFECTIVE-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-PORT-OF-LOADING       PIC X(5).
           05  BINB-PORT-OF-DISCHARGE     PIC X(5).
           05  BINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINB-FILLER          PIC X(32).
