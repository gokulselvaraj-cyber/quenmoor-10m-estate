      * ==================================================================
      * COPYBOOK : REFB03GJ - GULF BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB03GJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(12).
           05  REFB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFB-SETTLEMENT-DATE       PIC 9(8).
           05  REFB-SETTLEMENT-DATE-R REDEFINES REFB-SETTLEMENT-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-VOYAGE-REF            PIC X(16).
           05  REFB-LINE-COUNT            PIC S9(9) COMP.
           05  REFB-EFFECTIVE-DATE        PIC 9(8).
           05  REFB-EFFECTIVE-DATE-R REDEFINES REFB-EFFECTIVE-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFB-INSURED-NAME          PIC X(60).
           05  REFB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFB-UPDATED-TS            PIC X(26).
           05  REFB-CONTACT-EMAIL         PIC X(80).
           05  REFB-FILLER          PIC X(35).
