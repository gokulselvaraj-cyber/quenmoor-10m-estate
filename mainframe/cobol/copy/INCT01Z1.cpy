      * ==================================================================
      * COPYBOOK : INCT01Z1 - AMER TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT01Z1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(12).
           05  INCT-PORT-OF-LOADING       PIC X(5).
           05  INCT-CREATED-TS            PIC X(26).
           05  INCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCT-CONTACT-EMAIL         PIC X(80).
           05  INCT-INSURED-NAME          PIC X(60).
           05  INCT-VESSEL-NAME           PIC X(40).
           05  INCT-PRIORITY              PIC S9(9) COMP.
           05  INCT-CURRENCY-CODE         PIC X(3).
           05  INCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCT-LINE-COUNT            PIC S9(9) COMP.
           05  INCT-FILLER          PIC X(29).
