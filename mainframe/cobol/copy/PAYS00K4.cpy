      * ==================================================================
      * COPYBOOK : PAYS00K4 - EMEA STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS00K4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(16).
           05  PAYS-PERIL-CODE            PIC X(4).
           05  PAYS-VOYAGE-REF            PIC X(16).
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-PRIORITY              PIC S9(9) COMP.
           05  PAYS-PORT-OF-LOADING       PIC X(5).
           05  PAYS-LINE-COUNT            PIC S9(9) COMP.
           05  PAYS-CURRENCY-CODE         PIC X(3).
           05  PAYS-EFFECTIVE-DATE        PIC 9(8).
           05  PAYS-EFFECTIVE-DATE-R REDEFINES PAYS-EFFECTIVE-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYS-EXPIRY-DATE           PIC 9(8).
           05  PAYS-EXPIRY-DATE-R REDEFINES PAYS-EXPIRY-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-FILLER          PIC X(20).
