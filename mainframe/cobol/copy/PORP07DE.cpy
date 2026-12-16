      * ==================================================================
      * COPYBOOK : PORP07DE - IBERIA1PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP07DE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(12).
           05  PORP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORP-VESSEL-NAME           PIC X(40).
           05  PORP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORP-COUNTRY-CODE          PIC X(2).
           05  PORP-SURVEYOR-REF          PIC X(12).
           05  PORP-CANCELLED-FLAG        PIC X.
           05  PORP-LINE-COUNT            PIC S9(9) COMP.
           05  PORP-FILLER          PIC X(18).
