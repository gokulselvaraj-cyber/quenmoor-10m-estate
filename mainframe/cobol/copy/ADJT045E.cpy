      * ==================================================================
      * COPYBOOK : ADJT045E - BALTIC TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT045E.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(16).
           05  ADJT-SETTLEMENT-DATE       PIC 9(8).
           05  ADJT-SETTLEMENT-DATE-R REDEFINES ADJT-SETTLEMENT-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-VOYAGE-REF            PIC X(16).
           05  ADJT-SURVEYOR-REF          PIC X(12).
           05  ADJT-PRIORITY              PIC S9(9) COMP.
           05  ADJT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJT-LINE-COUNT            PIC S9(9) COMP.
           05  ADJT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJT-FILLER          PIC X(18).
