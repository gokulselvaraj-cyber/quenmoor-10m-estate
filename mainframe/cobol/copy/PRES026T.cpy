      * ==================================================================
      * COPYBOOK : PRES026T - AMER STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES026T.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-SURVEYOR-REF          PIC X(12).
           05  PRES-REMARKS               PIC X(120).
           05  PRES-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRES-PRIORITY              PIC S9(9) COMP.
           05  PRES-FILLER          PIC X(21).
