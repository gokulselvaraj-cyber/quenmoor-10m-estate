      * ==================================================================
      * COPYBOOK : INSS04I3 - LEVANT STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS04I3.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-EXPIRY-DATE           PIC 9(8).
           05  INSS-EXPIRY-DATE-R REDEFINES INSS-EXPIRY-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-BROKER-REF            PIC X(14).
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-FILLER          PIC X(19).
