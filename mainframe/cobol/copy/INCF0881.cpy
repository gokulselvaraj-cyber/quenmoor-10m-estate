      * ==================================================================
      * COPYBOOK : INCF0881 - GULF1FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF0881.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(16).
           05  INCF-VESSEL-NAME           PIC X(40).
           05  INCF-CURRENCY-CODE         PIC X(3).
           05  INCF-PORT-OF-LOADING       PIC X(5).
           05  INCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCF-SURVEYOR-REF          PIC X(12).
           05  INCF-PRIORITY              PIC S9(9) COMP.
           05  INCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCF-QUANTITY              PIC S9(9) COMP.
           05  INCF-FILLER          PIC X(17).
