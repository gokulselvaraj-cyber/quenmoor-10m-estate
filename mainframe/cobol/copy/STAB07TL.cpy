      * ==================================================================
      * COPYBOOK : STAB07TL - GULF1BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB07TL.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(12).
           05  STAB-LIEN-FLAG             PIC X.
           05  STAB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-PRIORITY              PIC S9(9) COMP.
           05  STAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-INSURED-NAME          PIC X(60).
           05  STAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAB-CREATED-TS            PIC X(26).
           05  STAB-TREATY-REF            PIC X(12).
           05  STAB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAB-EXPIRY-DATE           PIC 9(8).
           05  STAB-EXPIRY-DATE-R REDEFINES STAB-EXPIRY-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-VOYAGE-REF            PIC X(16).
           05  STAB-FILLER          PIC X(25).
