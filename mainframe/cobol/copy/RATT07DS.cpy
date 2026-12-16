      * ==================================================================
      * COPYBOOK : RATT07DS - IBERIA1TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT07DS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATT-LIEN-FLAG             PIC X.
           05  RATT-APPROVED-FLAG         PIC X.
           05  RATT-STATUS-CODE           PIC X(3).
           05  RATT-PORT-OF-LOADING       PIC X(5).
           05  RATT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATT-QUANTITY              PIC S9(9) COMP.
           05  RATT-LINE-COUNT            PIC S9(9) COMP.
           05  RATT-CONTACT-EMAIL         PIC X(80).
           05  RATT-SURVEYOR-REF          PIC X(12).
           05  RATT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATT-FILLER          PIC X(32).
