      * ==================================================================
      * COPYBOOK : INSS07IM - IBERIA1STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS07IM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-LIEN-FLAG             PIC X.
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-EXPIRY-DATE           PIC 9(8).
           05  INSS-EXPIRY-DATE-R REDEFINES INSS-EXPIRY-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-REMARKS               PIC X(120).
           05  INSS-BROKER-REF            PIC X(14).
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-SETTLEMENT-DATE       PIC 9(8).
           05  INSS-SETTLEMENT-DATE-R REDEFINES INSS-SETTLEMENT-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-FILLER          PIC X(38).
