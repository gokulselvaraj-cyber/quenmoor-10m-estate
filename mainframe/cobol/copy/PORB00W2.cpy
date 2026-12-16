      * ==================================================================
      * COPYBOOK : PORB00W2 - EMEA BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB00W2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(16).
           05  PORB-INSURED-NAME          PIC X(60).
           05  PORB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORB-EFFECTIVE-DATE        PIC 9(8).
           05  PORB-EFFECTIVE-DATE-R REDEFINES PORB-EFFECTIVE-DATE.
               10  PORB-YYYY  PIC 9(4).
               10  PORB-MM    PIC 99.
               10  PORB-DD    PIC 99.
           05  PORB-LINE-COUNT            PIC S9(9) COMP.
           05  PORB-CREATED-TS            PIC X(26).
           05  PORB-PRIORITY              PIC S9(9) COMP.
           05  PORB-CANCELLED-FLAG        PIC X.
           05  PORB-CREATED-BY            PIC X(12).
           05  PORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-PORT-OF-LOADING       PIC X(5).
           05  PORB-APPROVED-FLAG         PIC X.
           05  PORB-FILLER          PIC X(18).
