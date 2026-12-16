      * ==================================================================
      * COPYBOOK : RENH086H - GULF1HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH086H.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(10).
           05  RENH-TREATY-REF            PIC X(12).
           05  RENH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENH-PRIORITY              PIC S9(9) COMP.
           05  RENH-CONTACT-EMAIL         PIC X(80).
           05  RENH-COUNTRY-CODE          PIC X(2).
           05  RENH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-FILLER          PIC X(33).
