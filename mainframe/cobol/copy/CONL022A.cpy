      * ==================================================================
      * COPYBOOK : CONL022A - AMER LIABILITY CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL022A.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONTAINER-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-EXPIRY-DATE           PIC 9(8).
           05  CONL-EXPIRY-DATE-R REDEFINES CONL-EXPIRY-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-VOYAGE-REF            PIC X(16).
           05  CONL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONL-LINE-COUNT            PIC S9(9) COMP.
           05  CONL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONL-CANCELLED-FLAG        PIC X.
           05  CONL-FILLER          PIC X(26).
