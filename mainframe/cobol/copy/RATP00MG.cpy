      * ==================================================================
      * COPYBOOK : RATP00MG - EMEA PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP00MG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(10).
           05  RATP-LINE-COUNT            PIC S9(9) COMP.
           05  RATP-PRIORITY              PIC S9(9) COMP.
           05  RATP-QUANTITY              PIC S9(9) COMP.
           05  RATP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATP-CONTACT-EMAIL         PIC X(80).
           05  RATP-REMARKS               PIC X(120).
           05  RATP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-VESSEL-NAME           PIC X(40).
           05  RATP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATP-FILLER          PIC X(32).
