      * ==================================================================
      * COPYBOOK : RESB01RV - AMER BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB01RV.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(10).
           05  RESB-REMARKS               PIC X(120).
           05  RESB-SETTLEMENT-DATE       PIC 9(8).
           05  RESB-SETTLEMENT-DATE-R REDEFINES RESB-SETTLEMENT-DATE.
               10  RESB-YYYY  PIC 9(4).
               10  RESB-MM    PIC 99.
               10  RESB-DD    PIC 99.
           05  RESB-PORT-OF-LOADING       PIC X(5).
           05  RESB-CURRENCY-CODE         PIC X(3).
           05  RESB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESB-EXPIRY-DATE           PIC 9(8).
           05  RESB-EXPIRY-DATE-R REDEFINES RESB-EXPIRY-DATE.
               10  RESB-YYYY  PIC 9(4).
               10  RESB-MM    PIC 99.
               10  RESB-DD    PIC 99.
           05  RESB-PRIORITY              PIC S9(9) COMP.
           05  RESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESB-LIEN-FLAG             PIC X.
           05  RESB-FILLER          PIC X(35).
