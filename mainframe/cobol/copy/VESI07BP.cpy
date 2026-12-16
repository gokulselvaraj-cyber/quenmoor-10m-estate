      * ==================================================================
      * COPYBOOK : VESI07BP - IBERIA1INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI07BP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(12).
           05  VESI-SETTLEMENT-DATE       PIC 9(8).
           05  VESI-SETTLEMENT-DATE-R REDEFINES VESI-SETTLEMENT-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-PRIORITY              PIC S9(9) COMP.
           05  VESI-CURRENCY-CODE         PIC X(3).
           05  VESI-PORT-OF-DISCHARGE     PIC X(5).
           05  VESI-COUNTRY-CODE          PIC X(2).
           05  VESI-INSURED-NAME          PIC X(60).
           05  VESI-SURVEYOR-REF          PIC X(12).
           05  VESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESI-FILLER          PIC X(29).
