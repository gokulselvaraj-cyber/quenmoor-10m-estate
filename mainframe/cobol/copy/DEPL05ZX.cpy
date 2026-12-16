      * ==================================================================
      * COPYBOOK : DEPL05ZX - APAC1LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL05ZX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(10).
           05  DEPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPL-TREATY-REF            PIC X(12).
           05  DEPL-EXPIRY-DATE           PIC 9(8).
           05  DEPL-EXPIRY-DATE-R REDEFINES DEPL-EXPIRY-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-CREATED-BY            PIC X(12).
           05  DEPL-SURVEYOR-REF          PIC X(12).
           05  DEPL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPL-FILLER          PIC X(37).
