      * ==================================================================
      * COPYBOOK : HOLP00AZ - PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP00AZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(10).
           05  HOLP-SETTLEMENT-DATE       PIC 9(8).
           05  HOLP-SETTLEMENT-DATE-R REDEFINES HOLP-SETTLEMENT-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-PRIORITY              PIC S9(9) COMP.
           05  HOLP-LINE-COUNT            PIC S9(9) COMP.
           05  HOLP-APPROVED-FLAG         PIC X.
           05  HOLP-INSURED-NAME          PIC X(60).
           05  HOLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLP-VESSEL-NAME           PIC X(40).
           05  HOLP-FILLER          PIC X(27).
