      * ==================================================================
      * COPYBOOK : PREB0435 - BALTIC BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB0435.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(12).
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-VESSEL-NAME           PIC X(40).
           05  PREB-PORT-OF-LOADING       PIC X(5).
           05  PREB-EFFECTIVE-DATE        PIC 9(8).
           05  PREB-EFFECTIVE-DATE-R REDEFINES PREB-EFFECTIVE-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREB-SETTLEMENT-DATE       PIC 9(8).
           05  PREB-SETTLEMENT-DATE-R REDEFINES PREB-SETTLEMENT-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-PRIORITY              PIC S9(9) COMP.
           05  PREB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREB-APPROVED-FLAG         PIC X.
           05  PREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREB-FILLER          PIC X(33).
