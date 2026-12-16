      * ==================================================================
      * COPYBOOK : RENO01Z5 - AMER OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO01Z5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(10).
           05  RENO-REMARKS               PIC X(120).
           05  RENO-PRIORITY              PIC S9(9) COMP.
           05  RENO-CURRENCY-CODE         PIC X(3).
           05  RENO-PORT-OF-LOADING       PIC X(5).
           05  RENO-VOYAGE-REF            PIC X(16).
           05  RENO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENO-CONTACT-EMAIL         PIC X(80).
           05  RENO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENO-FILLER          PIC X(33).
