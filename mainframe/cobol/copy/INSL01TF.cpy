      * ==================================================================
      * COPYBOOK : INSL01TF - AMER LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL01TF.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-PRIORITY              PIC S9(9) COMP.
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-FILLER          PIC X(19).
