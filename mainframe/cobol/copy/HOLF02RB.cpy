      * ==================================================================
      * COPYBOOK : HOLF02RB - NORDIC FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF02RB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(12).
           05  HOLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLF-CURRENCY-CODE         PIC X(3).
           05  HOLF-VOYAGE-REF            PIC X(16).
           05  HOLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLF-APPROVED-FLAG         PIC X.
           05  HOLF-VESSEL-NAME           PIC X(40).
           05  HOLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLF-UPDATED-TS            PIC X(26).
           05  HOLF-LINE-COUNT            PIC S9(9) COMP.
           05  HOLF-REMARKS               PIC X(120).
           05  HOLF-FILLER          PIC X(39).
