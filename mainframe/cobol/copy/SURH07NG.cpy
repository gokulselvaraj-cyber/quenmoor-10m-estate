      * ==================================================================
      * COPYBOOK : SURH07NG - IBERIA1HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH07NG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-CURRENCY-CODE         PIC X(3).
           05  SURH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-PORT-OF-DISCHARGE     PIC X(5).
           05  SURH-CREATED-BY            PIC X(12).
           05  SURH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURH-PRIORITY              PIC S9(9) COMP.
           05  SURH-FILLER          PIC X(20).
