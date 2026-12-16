      * ==================================================================
      * COPYBOOK : EXCR009R - REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR009R.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-CREATED-TS            PIC X(26).
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-CURRENCY-CODE         PIC X(3).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-QUANTITY              PIC S9(9) COMP.
           05  EXCR-PRIORITY              PIC S9(9) COMP.
           05  EXCR-EXPIRY-DATE           PIC 9(8).
           05  EXCR-EXPIRY-DATE-R REDEFINES EXCR-EXPIRY-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-CREATED-BY            PIC X(12).
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(31).
