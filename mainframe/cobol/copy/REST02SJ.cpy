      * ==================================================================
      * COPYBOOK : REST02SJ - IBERIA TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST02SJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-SETTLEMENT-DATE       PIC 9(8).
           05  REST-SETTLEMENT-DATE-R REDEFINES REST-SETTLEMENT-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-CARGO-CLASS           PIC X(4).
           05  REST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REST-PRIORITY              PIC S9(9) COMP.
           05  REST-VESSEL-NAME           PIC X(40).
           05  REST-REMARKS               PIC X(120).
           05  REST-CANCELLED-FLAG        PIC X.
           05  REST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-CREATED-BY            PIC X(12).
           05  REST-CONTACT-EMAIL         PIC X(80).
           05  REST-FILLER          PIC X(35).
