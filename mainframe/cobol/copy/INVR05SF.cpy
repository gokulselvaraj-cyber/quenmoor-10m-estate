      * ==================================================================
      * COPYBOOK : INVR05SF - APAC1REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR05SF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(12).
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-QUANTITY              PIC S9(9) COMP.
           05  INVR-REMARKS               PIC X(120).
           05  INVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVR-EXPIRY-DATE           PIC 9(8).
           05  INVR-EXPIRY-DATE-R REDEFINES INVR-EXPIRY-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-SURVEYOR-REF          PIC X(12).
           05  INVR-CANCELLED-FLAG        PIC X.
           05  INVR-FILLER          PIC X(31).
