      * ==================================================================
      * COPYBOOK : PAYL06RG - NORDIC1LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL06RG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(16).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-EXPIRY-DATE           PIC 9(8).
           05  PAYL-EXPIRY-DATE-R REDEFINES PAYL-EXPIRY-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-TREATY-REF            PIC X(12).
           05  PAYL-APPROVED-FLAG         PIC X.
           05  PAYL-PERIL-CODE            PIC X(4).
           05  PAYL-PRIORITY              PIC S9(9) COMP.
           05  PAYL-INSURED-NAME          PIC X(60).
           05  PAYL-LINE-COUNT            PIC S9(9) COMP.
           05  PAYL-CREATED-BY            PIC X(12).
           05  PAYL-STATUS-CODE           PIC X(3).
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-CARGO-CLASS           PIC X(4).
           05  PAYL-FILLER          PIC X(20).
