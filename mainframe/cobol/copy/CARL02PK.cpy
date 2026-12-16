      * ==================================================================
      * COPYBOOK : CARL02PK - NORDIC LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL02PK.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(12).
           05  CARL-PERIL-CODE            PIC X(4).
           05  CARL-PRIORITY              PIC S9(9) COMP.
           05  CARL-TREATY-REF            PIC X(12).
           05  CARL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARL-SETTLEMENT-DATE       PIC 9(8).
           05  CARL-SETTLEMENT-DATE-R REDEFINES CARL-SETTLEMENT-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-PORT-OF-LOADING       PIC X(5).
           05  CARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-COUNTRY-CODE          PIC X(2).
           05  CARL-VESSEL-NAME           PIC X(40).
           05  CARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARL-FILLER          PIC X(24).
