      * ==================================================================
      * COPYBOOK : PAYL07VG - GULF1LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL07VG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(16).
           05  PAYL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYL-BROKER-REF            PIC X(14).
           05  PAYL-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYL-COUNTRY-CODE          PIC X(2).
           05  PAYL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-CONTACT-EMAIL         PIC X(80).
           05  PAYL-PERIL-CODE            PIC X(4).
           05  PAYL-EXPIRY-DATE           PIC 9(8).
           05  PAYL-EXPIRY-DATE-R REDEFINES PAYL-EXPIRY-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-APPROVED-FLAG         PIC X.
           05  PAYL-CARGO-CLASS           PIC X(4).
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-FILLER          PIC X(20).
