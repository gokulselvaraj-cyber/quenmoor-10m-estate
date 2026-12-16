      * ==================================================================
      * COPYBOOK : BORI05U9 - APAC1INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI05U9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(10).
           05  BORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORI-SETTLEMENT-DATE       PIC 9(8).
           05  BORI-SETTLEMENT-DATE-R REDEFINES BORI-SETTLEMENT-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-PORT-OF-DISCHARGE     PIC X(5).
           05  BORI-CREATED-BY            PIC X(12).
           05  BORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORI-VOYAGE-REF            PIC X(16).
           05  BORI-FILLER          PIC X(25).
