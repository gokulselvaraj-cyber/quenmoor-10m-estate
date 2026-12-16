      * ==================================================================
      * COPYBOOK : REFO06BV - AMER1OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO06BV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(16).
           05  REFO-SURVEYOR-REF          PIC X(12).
           05  REFO-SETTLEMENT-DATE       PIC 9(8).
           05  REFO-SETTLEMENT-DATE-R REDEFINES REFO-SETTLEMENT-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFO-PORT-OF-DISCHARGE     PIC X(5).
           05  REFO-COUNTRY-CODE          PIC X(2).
           05  REFO-CREATED-BY            PIC X(12).
           05  REFO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFO-LINE-COUNT            PIC S9(9) COMP.
           05  REFO-APPROVED-FLAG         PIC X.
           05  REFO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFO-QUANTITY              PIC S9(9) COMP.
           05  REFO-FILLER          PIC X(35).
