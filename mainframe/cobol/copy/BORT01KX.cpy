      * ==================================================================
      * COPYBOOK : BORT01KX - APAC TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT01KX.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(12).
           05  BORT-SURVEYOR-REF          PIC X(12).
           05  BORT-INSURED-NAME          PIC X(60).
           05  BORT-SETTLEMENT-DATE       PIC 9(8).
           05  BORT-SETTLEMENT-DATE-R REDEFINES BORT-SETTLEMENT-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-PRIORITY              PIC S9(9) COMP.
           05  BORT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORT-PORT-OF-DISCHARGE     PIC X(5).
           05  BORT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORT-APPROVED-FLAG         PIC X.
           05  BORT-EXPIRY-DATE           PIC 9(8).
           05  BORT-EXPIRY-DATE-R REDEFINES BORT-EXPIRY-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORT-CARGO-CLASS           PIC X(4).
           05  BORT-TREATY-REF            PIC X(12).
           05  BORT-FILLER          PIC X(25).
