      * ==================================================================
      * COPYBOOK : RECF03BZ - IBERIA FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF03BZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-EFFECTIVE-DATE        PIC 9(8).
           05  RECF-EFFECTIVE-DATE-R REDEFINES RECF-EFFECTIVE-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(39).
