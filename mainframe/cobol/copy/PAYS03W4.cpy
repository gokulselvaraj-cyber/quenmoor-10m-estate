      * ==================================================================
      * COPYBOOK : PAYS03W4 - BALTIC STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS03W4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-SETTLEMENT-DATE       PIC 9(8).
           05  PAYS-SETTLEMENT-DATE-R REDEFINES PAYS-SETTLEMENT-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-REMARKS               PIC X(120).
           05  PAYS-EFFECTIVE-DATE        PIC 9(8).
           05  PAYS-EFFECTIVE-DATE-R REDEFINES PAYS-EFFECTIVE-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-TREATY-REF            PIC X(12).
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-LINE-COUNT            PIC S9(9) COMP.
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-FILLER          PIC X(20).
