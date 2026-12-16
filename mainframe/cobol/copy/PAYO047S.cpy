      * ==================================================================
      * COPYBOOK : PAYO047S - BALTIC OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO047S.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(10).
           05  PAYO-CREATED-BY            PIC X(12).
           05  PAYO-PORT-OF-LOADING       PIC X(5).
           05  PAYO-CURRENCY-CODE         PIC X(3).
           05  PAYO-REMARKS               PIC X(120).
           05  PAYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYO-CARGO-CLASS           PIC X(4).
           05  PAYO-EFFECTIVE-DATE        PIC 9(8).
           05  PAYO-EFFECTIVE-DATE-R REDEFINES PAYO-EFFECTIVE-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-LIEN-FLAG             PIC X.
           05  PAYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYO-FILLER          PIC X(32).
