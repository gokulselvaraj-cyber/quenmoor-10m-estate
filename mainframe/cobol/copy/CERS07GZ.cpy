      * ==================================================================
      * COPYBOOK : CERS07GZ - IBERIA1STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS07GZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(16).
           05  CERS-UPDATED-TS            PIC X(26).
           05  CERS-CONTACT-EMAIL         PIC X(80).
           05  CERS-CREATED-TS            PIC X(26).
           05  CERS-SETTLEMENT-DATE       PIC 9(8).
           05  CERS-SETTLEMENT-DATE-R REDEFINES CERS-SETTLEMENT-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-QUANTITY              PIC S9(9) COMP.
           05  CERS-PRIORITY              PIC S9(9) COMP.
           05  CERS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERS-CARGO-CLASS           PIC X(4).
           05  CERS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERS-FILLER          PIC X(27).
