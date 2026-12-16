      * ==================================================================
      * COPYBOOK : LEDP03JD - GULF PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP03JD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(12).
           05  LEDP-APPROVED-FLAG         PIC X.
           05  LEDP-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDP-VESSEL-NAME           PIC X(40).
           05  LEDP-STATUS-CODE           PIC X(3).
           05  LEDP-LINE-COUNT            PIC S9(9) COMP.
           05  LEDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDP-REMARKS               PIC X(120).
           05  LEDP-SETTLEMENT-DATE       PIC 9(8).
           05  LEDP-SETTLEMENT-DATE-R REDEFINES LEDP-SETTLEMENT-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-BROKER-REF            PIC X(14).
           05  LEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDP-EFFECTIVE-DATE        PIC 9(8).
           05  LEDP-EFFECTIVE-DATE-R REDEFINES LEDP-EFFECTIVE-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-TREATY-REF            PIC X(12).
           05  LEDP-FILLER          PIC X(17).
