      * ==================================================================
      * COPYBOOK : ROUS01VO - AMER STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS01VO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(10).
           05  ROUS-TREATY-REF            PIC X(12).
           05  ROUS-SURVEYOR-REF          PIC X(12).
           05  ROUS-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUS-COUNTRY-CODE          PIC X(2).
           05  ROUS-SETTLEMENT-DATE       PIC 9(8).
           05  ROUS-SETTLEMENT-DATE-R REDEFINES ROUS-SETTLEMENT-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-VOYAGE-REF            PIC X(16).
           05  ROUS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUS-CREATED-BY            PIC X(12).
           05  ROUS-BROKER-REF            PIC X(14).
           05  ROUS-LINE-COUNT            PIC S9(9) COMP.
           05  ROUS-FILLER          PIC X(28).
