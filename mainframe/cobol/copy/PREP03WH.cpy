      * ==================================================================
      * COPYBOOK : PREP03WH - BALTIC PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP03WH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-UPDATED-TS            PIC X(26).
           05  PREP-LINE-COUNT            PIC S9(9) COMP.
           05  PREP-BROKER-REF            PIC X(14).
           05  PREP-STATUS-CODE           PIC X(3).
           05  PREP-EXPIRY-DATE           PIC 9(8).
           05  PREP-EXPIRY-DATE-R REDEFINES PREP-EXPIRY-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREP-SETTLEMENT-DATE       PIC 9(8).
           05  PREP-SETTLEMENT-DATE-R REDEFINES PREP-SETTLEMENT-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-APPROVED-FLAG         PIC X.
           05  PREP-FILLER          PIC X(33).
