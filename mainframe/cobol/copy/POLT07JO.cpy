      * ==================================================================
      * COPYBOOK : POLT07JO - IBERIA1TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT07JO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(16).
           05  POLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-CREATED-TS            PIC X(26).
           05  POLT-CREATED-BY            PIC X(12).
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-LINE-COUNT            PIC S9(9) COMP.
           05  POLT-PRIORITY              PIC S9(9) COMP.
           05  POLT-CANCELLED-FLAG        PIC X.
           05  POLT-FILLER          PIC X(28).
