      * ==================================================================
      * COPYBOOK : SURF032G - IBERIA FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF032G.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(10).
           05  SURF-INSURED-NAME          PIC X(60).
           05  SURF-VESSEL-NAME           PIC X(40).
           05  SURF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURF-PRIORITY              PIC S9(9) COMP.
           05  SURF-CANCELLED-FLAG        PIC X.
           05  SURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURF-STATUS-CODE           PIC X(3).
           05  SURF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURF-CURRENCY-CODE         PIC X(3).
           05  SURF-TREATY-REF            PIC X(12).
           05  SURF-LIEN-FLAG             PIC X.
           05  SURF-FILLER          PIC X(32).
