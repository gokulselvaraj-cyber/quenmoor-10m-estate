      * ==================================================================
      * COPYBOOK : RECT02MZ - NORDIC TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT02MZ.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECT-VESSEL-NAME           PIC X(40).
           05  RECT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-CONTACT-EMAIL         PIC X(80).
           05  RECT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECT-CURRENCY-CODE         PIC X(3).
           05  RECT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECT-FILLER          PIC X(27).
