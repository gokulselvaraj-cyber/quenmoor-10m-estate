      * ==================================================================
      * COPYBOOK : RETR07TK - GULF1REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR07TK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(10).
           05  RETR-COUNTRY-CODE          PIC X(2).
           05  RETR-SURVEYOR-REF          PIC X(12).
           05  RETR-SETTLEMENT-DATE       PIC 9(8).
           05  RETR-SETTLEMENT-DATE-R REDEFINES RETR-SETTLEMENT-DATE.
               10  RETR-YYYY  PIC 9(4).
               10  RETR-MM    PIC 99.
               10  RETR-DD    PIC 99.
           05  RETR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETR-PRIORITY              PIC S9(9) COMP.
           05  RETR-STATUS-CODE           PIC X(3).
           05  RETR-TREATY-REF            PIC X(12).
           05  RETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETR-FILLER          PIC X(24).
