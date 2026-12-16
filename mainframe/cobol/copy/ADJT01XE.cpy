      * ==================================================================
      * COPYBOOK : ADJT01XE - AMER TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT01XE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(16).
           05  ADJT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJT-EXPIRY-DATE           PIC 9(8).
           05  ADJT-EXPIRY-DATE-R REDEFINES ADJT-EXPIRY-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-PRIORITY              PIC S9(9) COMP.
           05  ADJT-SURVEYOR-REF          PIC X(12).
           05  ADJT-CURRENCY-CODE         PIC X(3).
           05  ADJT-SETTLEMENT-DATE       PIC 9(8).
           05  ADJT-SETTLEMENT-DATE-R REDEFINES ADJT-SETTLEMENT-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-TREATY-REF            PIC X(12).
           05  ADJT-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJT-FILLER          PIC X(18).
