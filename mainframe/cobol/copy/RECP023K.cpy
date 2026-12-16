      * ==================================================================
      * COPYBOOK : RECP023K - AMER PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP023K.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(12).
           05  RECP-PRIORITY              PIC S9(9) COMP.
           05  RECP-EFFECTIVE-DATE        PIC 9(8).
           05  RECP-EFFECTIVE-DATE-R REDEFINES RECP-EFFECTIVE-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-QUANTITY              PIC S9(9) COMP.
           05  RECP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-BROKER-REF            PIC X(14).
           05  RECP-CURRENCY-CODE         PIC X(3).
           05  RECP-TREATY-REF            PIC X(12).
           05  RECP-SETTLEMENT-DATE       PIC 9(8).
           05  RECP-SETTLEMENT-DATE-R REDEFINES RECP-SETTLEMENT-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-FILLER          PIC X(24).
