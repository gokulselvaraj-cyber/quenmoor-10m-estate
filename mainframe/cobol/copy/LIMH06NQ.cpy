      * ==================================================================
      * COPYBOOK : LIMH06NQ - AMER1HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH06NQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(12).
           05  LIMH-CREATED-BY            PIC X(12).
           05  LIMH-TREATY-REF            PIC X(12).
           05  LIMH-SETTLEMENT-DATE       PIC 9(8).
           05  LIMH-SETTLEMENT-DATE-R REDEFINES LIMH-SETTLEMENT-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-STATUS-CODE           PIC X(3).
           05  LIMH-FILLER          PIC X(30).
