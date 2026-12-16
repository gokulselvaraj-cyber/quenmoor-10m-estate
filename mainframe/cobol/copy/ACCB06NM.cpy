      * ==================================================================
      * COPYBOOK : ACCB06NM - AMER1BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB06NM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(16).
           05  ACCB-CONTACT-EMAIL         PIC X(80).
           05  ACCB-COUNTRY-CODE          PIC X(2).
           05  ACCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCB-CREATED-BY            PIC X(12).
           05  ACCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCB-INSURED-NAME          PIC X(60).
           05  ACCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCB-SETTLEMENT-DATE       PIC 9(8).
           05  ACCB-SETTLEMENT-DATE-R REDEFINES ACCB-SETTLEMENT-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-EFFECTIVE-DATE        PIC 9(8).
           05  ACCB-EFFECTIVE-DATE-R REDEFINES ACCB-EFFECTIVE-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-PRIORITY              PIC S9(9) COMP.
           05  ACCB-QUANTITY              PIC S9(9) COMP.
           05  ACCB-FILLER          PIC X(26).
