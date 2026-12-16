      * ==================================================================
      * COPYBOOK : REFI05EJ - EMEA1INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI05EJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(12).
           05  REFI-PRIORITY              PIC S9(9) COMP.
           05  REFI-TREATY-REF            PIC X(12).
           05  REFI-CURRENCY-CODE         PIC X(3).
           05  REFI-LINE-COUNT            PIC S9(9) COMP.
           05  REFI-COUNTRY-CODE          PIC X(2).
           05  REFI-PORT-OF-DISCHARGE     PIC X(5).
           05  REFI-PORT-OF-LOADING       PIC X(5).
           05  REFI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFI-FILLER          PIC X(35).
