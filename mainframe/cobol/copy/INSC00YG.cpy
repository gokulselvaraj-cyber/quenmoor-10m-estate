      * ==================================================================
      * COPYBOOK : INSC00YG - EMEA CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC00YG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-LINE-COUNT            PIC S9(9) COMP.
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(32).
