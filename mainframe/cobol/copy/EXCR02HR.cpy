      * ==================================================================
      * COPYBOOK : EXCR02HR - NORDIC REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR02HR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-CREATED-BY            PIC X(12).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-PERIL-CODE            PIC X(4).
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-CREATED-TS            PIC X(26).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-SETTLEMENT-DATE       PIC 9(8).
           05  EXCR-SETTLEMENT-DATE-R REDEFINES EXCR-SETTLEMENT-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-FILLER          PIC X(31).
