      * ==================================================================
      * COPYBOOK : ACCI01XM - AMER INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI01XM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(10).
           05  ACCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCI-EXPIRY-DATE           PIC 9(8).
           05  ACCI-EXPIRY-DATE-R REDEFINES ACCI-EXPIRY-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-EFFECTIVE-DATE        PIC 9(8).
           05  ACCI-EFFECTIVE-DATE-R REDEFINES ACCI-EFFECTIVE-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCI-SETTLEMENT-DATE       PIC 9(8).
           05  ACCI-SETTLEMENT-DATE-R REDEFINES ACCI-SETTLEMENT-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-PRIORITY              PIC S9(9) COMP.
           05  ACCI-STATUS-CODE           PIC X(3).
           05  ACCI-PORT-OF-LOADING       PIC X(5).
           05  ACCI-BROKER-REF            PIC X(14).
           05  ACCI-FILLER          PIC X(26).
