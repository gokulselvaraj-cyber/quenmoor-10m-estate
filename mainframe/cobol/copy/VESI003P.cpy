      * ==================================================================
      * COPYBOOK : VESI003P - INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI003P.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(16).
           05  VESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESI-PORT-OF-LOADING       PIC X(5).
           05  VESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESI-PORT-OF-DISCHARGE     PIC X(5).
           05  VESI-APPROVED-FLAG         PIC X.
           05  VESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESI-PRIORITY              PIC S9(9) COMP.
           05  VESI-CANCELLED-FLAG        PIC X.
           05  VESI-FILLER          PIC X(29).
