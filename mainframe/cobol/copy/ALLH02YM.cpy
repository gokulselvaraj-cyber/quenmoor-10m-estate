      * ==================================================================
      * COPYBOOK : ALLH02YM - IBERIA HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH02YM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(16).
           05  ALLH-STATUS-CODE           PIC X(3).
           05  ALLH-REMARKS               PIC X(120).
           05  ALLH-LINE-COUNT            PIC S9(9) COMP.
           05  ALLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLH-TREATY-REF            PIC X(12).
           05  ALLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-UPDATED-TS            PIC X(26).
           05  ALLH-VESSEL-NAME           PIC X(40).
           05  ALLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLH-PRIORITY              PIC S9(9) COMP.
           05  ALLH-EXPIRY-DATE           PIC 9(8).
           05  ALLH-EXPIRY-DATE-R REDEFINES ALLH-EXPIRY-DATE.
               10  ALLH-YYYY  PIC 9(4).
               10  ALLH-MM    PIC 99.
               10  ALLH-DD    PIC 99.
           05  ALLH-FILLER          PIC X(38).
