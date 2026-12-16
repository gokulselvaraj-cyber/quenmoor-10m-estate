      * ==================================================================
      * COPYBOOK : WARB025Z - AMER BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB025Z.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(10).
           05  WARB-SURVEYOR-REF          PIC X(12).
           05  WARB-CREATED-BY            PIC X(12).
           05  WARB-COUNTRY-CODE          PIC X(2).
           05  WARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-TREATY-REF            PIC X(12).
           05  WARB-CREATED-TS            PIC X(26).
           05  WARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARB-FILLER          PIC X(39).
