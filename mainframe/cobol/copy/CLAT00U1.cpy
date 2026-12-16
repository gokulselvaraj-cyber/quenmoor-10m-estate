      * ==================================================================
      * COPYBOOK : CLAT00U1 - EMEA TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT00U1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-EFFECTIVE-DATE        PIC 9(8).
           05  CLAT-EFFECTIVE-DATE-R REDEFINES CLAT-EFFECTIVE-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-TREATY-REF            PIC X(12).
           05  CLAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-FILLER          PIC X(17).
