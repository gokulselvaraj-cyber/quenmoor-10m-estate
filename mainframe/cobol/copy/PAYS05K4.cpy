      * ==================================================================
      * COPYBOOK : PAYS05K4 - APAC1STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS05K4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYS-CREATED-BY            PIC X(12).
           05  PAYS-VOYAGE-REF            PIC X(16).
           05  PAYS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYS-PERIL-CODE            PIC X(4).
           05  PAYS-BROKER-REF            PIC X(14).
           05  PAYS-SURVEYOR-REF          PIC X(12).
           05  PAYS-APPROVED-FLAG         PIC X.
           05  PAYS-QUANTITY              PIC S9(9) COMP.
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-SETTLEMENT-DATE       PIC 9(8).
           05  PAYS-SETTLEMENT-DATE-R REDEFINES PAYS-SETTLEMENT-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-FILLER          PIC X(20).
