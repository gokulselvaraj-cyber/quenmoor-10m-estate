      * ==================================================================
      * COPYBOOK : REFI04UJ - LEVANT INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI04UJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(12).
           05  REFI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFI-TREATY-REF            PIC X(12).
           05  REFI-CREATED-BY            PIC X(12).
           05  REFI-EFFECTIVE-DATE        PIC 9(8).
           05  REFI-EFFECTIVE-DATE-R REDEFINES REFI-EFFECTIVE-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFI-BROKER-REF            PIC X(14).
           05  REFI-QUANTITY              PIC S9(9) COMP.
           05  REFI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFI-PORT-OF-DISCHARGE     PIC X(5).
           05  REFI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFI-FILLER          PIC X(35).
