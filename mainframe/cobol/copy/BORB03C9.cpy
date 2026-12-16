      * ==================================================================
      * COPYBOOK : BORB03C9 - GULF BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB03C9.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(12).
           05  BORB-TREATY-REF            PIC X(12).
           05  BORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORB-SURVEYOR-REF          PIC X(12).
           05  BORB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORB-PERIL-CODE            PIC X(4).
           05  BORB-CREATED-BY            PIC X(12).
           05  BORB-REMARKS               PIC X(120).
           05  BORB-FILLER          PIC X(25).
