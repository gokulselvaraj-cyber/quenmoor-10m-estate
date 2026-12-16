      * ==================================================================
      * COPYBOOK : PAYF01E4 - APAC FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF01E4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(16).
           05  PAYF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYF-EFFECTIVE-DATE        PIC 9(8).
           05  PAYF-EFFECTIVE-DATE-R REDEFINES PAYF-EFFECTIVE-DATE.
               10  PAYF-YYYY  PIC 9(4).
               10  PAYF-MM    PIC 99.
               10  PAYF-DD    PIC 99.
           05  PAYF-APPROVED-FLAG         PIC X.
           05  PAYF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYF-LIEN-FLAG             PIC X.
           05  PAYF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYF-PRIORITY              PIC S9(9) COMP.
           05  PAYF-FILLER          PIC X(20).
