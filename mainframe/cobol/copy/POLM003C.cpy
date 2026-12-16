      * ==================================================================
      * COPYBOOK : POLM003C - MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM003C.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(16).
           05  POLM-INSURED-NAME          PIC X(60).
           05  POLM-VESSEL-NAME           PIC X(40).
           05  POLM-PORT-OF-LOADING       PIC X(5).
           05  POLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLM-VOYAGE-REF            PIC X(16).
           05  POLM-LINE-COUNT            PIC S9(9) COMP.
           05  POLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLM-TREATY-REF            PIC X(12).
           05  POLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLM-FILLER          PIC X(16).
