      * ==================================================================
      * COPYBOOK : SURF00UG - EMEA FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF00UG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(10).
           05  SURF-BROKER-REF            PIC X(14).
           05  SURF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURF-LIEN-FLAG             PIC X.
           05  SURF-QUANTITY              PIC S9(9) COMP.
           05  SURF-LINE-COUNT            PIC S9(9) COMP.
           05  SURF-APPROVED-FLAG         PIC X.
           05  SURF-FILLER          PIC X(32).
