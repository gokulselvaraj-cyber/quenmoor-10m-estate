      * ==================================================================
      * COPYBOOK : PAYR02ES - NORDIC REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR02ES.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(12).
           05  PAYR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-LIEN-FLAG             PIC X.
           05  PAYR-EFFECTIVE-DATE        PIC 9(8).
           05  PAYR-EFFECTIVE-DATE-R REDEFINES PAYR-EFFECTIVE-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYR-PERIL-CODE            PIC X(4).
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-COUNTRY-CODE          PIC X(2).
           05  PAYR-LINE-COUNT            PIC S9(9) COMP.
           05  PAYR-CREATED-TS            PIC X(26).
           05  PAYR-APPROVED-FLAG         PIC X.
           05  PAYR-FILLER          PIC X(20).
