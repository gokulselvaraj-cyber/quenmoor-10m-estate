      * ==================================================================
      * COPYBOOK : INSS04QM - LEVANT STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS04QM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-COUNTRY-CODE          PIC X(2).
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-EXPIRY-DATE           PIC 9(8).
           05  INSS-EXPIRY-DATE-R REDEFINES INSS-EXPIRY-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-FILLER          PIC X(38).
