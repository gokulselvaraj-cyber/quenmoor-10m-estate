      * ==================================================================
      * COPYBOOK : REFO06VV - NORDIC1OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO06VV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(12).
           05  REFO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFO-STATUS-CODE           PIC X(3).
           05  REFO-PRIORITY              PIC S9(9) COMP.
           05  REFO-CURRENCY-CODE         PIC X(3).
           05  REFO-EXPIRY-DATE           PIC 9(8).
           05  REFO-EXPIRY-DATE-R REDEFINES REFO-EXPIRY-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-PORT-OF-LOADING       PIC X(5).
           05  REFO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFO-FILLER          PIC X(35).
