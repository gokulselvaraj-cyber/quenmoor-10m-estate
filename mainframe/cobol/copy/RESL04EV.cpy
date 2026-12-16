      * ==================================================================
      * COPYBOOK : RESL04EV - BALTIC LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL04EV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESL-CREATED-TS            PIC X(26).
           05  RESL-PRIORITY              PIC S9(9) COMP.
           05  RESL-VOYAGE-REF            PIC X(16).
           05  RESL-VESSEL-NAME           PIC X(40).
           05  RESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESL-COUNTRY-CODE          PIC X(2).
           05  RESL-CURRENCY-CODE         PIC X(3).
           05  RESL-INSURED-NAME          PIC X(60).
           05  RESL-CONTACT-EMAIL         PIC X(80).
           05  RESL-FILLER          PIC X(23).
