      * ==================================================================
      * COPYBOOK : SALS02K9 - NORDIC STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS02K9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(16).
           05  SALS-SETTLEMENT-DATE       PIC 9(8).
           05  SALS-SETTLEMENT-DATE-R REDEFINES SALS-SETTLEMENT-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-APPROVED-FLAG         PIC X.
           05  SALS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALS-CREATED-BY            PIC X(12).
           05  SALS-TREATY-REF            PIC X(12).
           05  SALS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-FILLER          PIC X(25).
