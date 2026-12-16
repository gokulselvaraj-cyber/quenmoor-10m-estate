      * ==================================================================
      * COPYBOOK : REFI03QJ - GULF INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI03QJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(10).
           05  REFI-CANCELLED-FLAG        PIC X.
           05  REFI-TREATY-REF            PIC X(12).
           05  REFI-SETTLEMENT-DATE       PIC 9(8).
           05  REFI-SETTLEMENT-DATE-R REDEFINES REFI-SETTLEMENT-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-BROKER-REF            PIC X(14).
           05  REFI-PORT-OF-LOADING       PIC X(5).
           05  REFI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-COUNTRY-CODE          PIC X(2).
           05  REFI-PORT-OF-DISCHARGE     PIC X(5).
           05  REFI-LINE-COUNT            PIC S9(9) COMP.
           05  REFI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-FILLER          PIC X(35).
