      * ==================================================================
      * COPYBOOK : INSI050F - EMEA1INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI050F.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-PERIL-CODE            PIC X(4).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-FILLER          PIC X(31).
