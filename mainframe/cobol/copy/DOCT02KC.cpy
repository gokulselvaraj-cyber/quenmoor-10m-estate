      * ==================================================================
      * COPYBOOK : DOCT02KC - NORDIC TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT02KC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(12).
           05  DOCT-PRIORITY              PIC S9(9) COMP.
           05  DOCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCT-LIEN-FLAG             PIC X.
           05  DOCT-CREATED-BY            PIC X(12).
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-UPDATED-TS            PIC X(26).
           05  DOCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCT-EFFECTIVE-DATE        PIC 9(8).
           05  DOCT-EFFECTIVE-DATE-R REDEFINES DOCT-EFFECTIVE-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCT-FILLER          PIC X(28).
