      * ==================================================================
      * COPYBOOK : INVI02S3 - IBERIA INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI02S3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-PORT-OF-LOADING       PIC X(5).
           05  INVI-SURVEYOR-REF          PIC X(12).
           05  INVI-LINE-COUNT            PIC S9(9) COMP.
           05  INVI-VESSEL-NAME           PIC X(40).
           05  INVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVI-CANCELLED-FLAG        PIC X.
           05  INVI-STATUS-CODE           PIC X(3).
           05  INVI-EFFECTIVE-DATE        PIC 9(8).
           05  INVI-EFFECTIVE-DATE-R REDEFINES INVI-EFFECTIVE-DATE.
               10  INVI-YYYY  PIC 9(4).
               10  INVI-MM    PIC 99.
               10  INVI-DD    PIC 99.
           05  INVI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-FILLER          PIC X(19).
