      * ==================================================================
      * COPYBOOK : PAYL02VG - IBERIA LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL02VG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(16).
           05  PAYL-EXPIRY-DATE           PIC 9(8).
           05  PAYL-EXPIRY-DATE-R REDEFINES PAYL-EXPIRY-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-STATUS-CODE           PIC X(3).
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-APPROVED-FLAG         PIC X.
           05  PAYL-CREATED-TS            PIC X(26).
           05  PAYL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYL-FILLER          PIC X(20).
