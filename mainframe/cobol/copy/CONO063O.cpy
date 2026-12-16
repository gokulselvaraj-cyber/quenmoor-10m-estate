      * ==================================================================
      * COPYBOOK : CONO063O - APAC1OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO063O.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-CREATED-BY            PIC X(12).
           05  CONO-REMARKS               PIC X(120).
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONO-SETTLEMENT-DATE       PIC 9(8).
           05  CONO-SETTLEMENT-DATE-R REDEFINES CONO-SETTLEMENT-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CURRENCY-CODE         PIC X(3).
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-PORT-OF-DISCHARGE     PIC X(5).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-FILLER          PIC X(28).
