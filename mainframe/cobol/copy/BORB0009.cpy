      * ==================================================================
      * COPYBOOK : BORB0009 - BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB0009.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(10).
           05  BORB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORB-SURVEYOR-REF          PIC X(12).
           05  BORB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORB-EFFECTIVE-DATE        PIC 9(8).
           05  BORB-EFFECTIVE-DATE-R REDEFINES BORB-EFFECTIVE-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-INSURED-NAME          PIC X(60).
           05  BORB-PORT-OF-DISCHARGE     PIC X(5).
           05  BORB-TREATY-REF            PIC X(12).
           05  BORB-PRIORITY              PIC S9(9) COMP.
           05  BORB-FILLER          PIC X(25).
