      * ==================================================================
      * COPYBOOK : INVI03W3 - BALTIC INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI03W3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(16).
           05  INVI-CANCELLED-FLAG        PIC X.
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-VOYAGE-REF            PIC X(16).
           05  INVI-INSURED-NAME          PIC X(60).
           05  INVI-TREATY-REF            PIC X(12).
           05  INVI-CREATED-TS            PIC X(26).
           05  INVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVI-SURVEYOR-REF          PIC X(12).
           05  INVI-EXPIRY-DATE           PIC 9(8).
           05  INVI-EXPIRY-DATE-R REDEFINES INVI-EXPIRY-DATE.
               10  INVI-YYYY  PIC 9(4).
               10  INVI-MM    PIC 99.
               10  INVI-DD    PIC 99.
           05  INVI-PORT-OF-LOADING       PIC X(5).
           05  INVI-VESSEL-NAME           PIC X(40).
           05  INVI-FILLER          PIC X(19).
