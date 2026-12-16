      * ==================================================================
      * COPYBOOK : BORB05K9 - APAC1BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB05K9.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(12).
           05  BORB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORB-VOYAGE-REF            PIC X(16).
           05  BORB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORB-EFFECTIVE-DATE        PIC 9(8).
           05  BORB-EFFECTIVE-DATE-R REDEFINES BORB-EFFECTIVE-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-SURVEYOR-REF          PIC X(12).
           05  BORB-CURRENCY-CODE         PIC X(3).
           05  BORB-VESSEL-NAME           PIC X(40).
           05  BORB-PORT-OF-LOADING       PIC X(5).
           05  BORB-TREATY-REF            PIC X(12).
           05  BORB-FILLER          PIC X(25).
