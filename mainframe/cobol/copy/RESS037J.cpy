      * ==================================================================
      * COPYBOOK : RESS037J - IBERIA STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS037J.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(16).
           05  RESS-STATUS-CODE           PIC X(3).
           05  RESS-APPROVED-FLAG         PIC X.
           05  RESS-LIEN-FLAG             PIC X.
           05  RESS-SETTLEMENT-DATE       PIC 9(8).
           05  RESS-SETTLEMENT-DATE-R REDEFINES RESS-SETTLEMENT-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESS-REMARKS               PIC X(120).
           05  RESS-PORT-OF-LOADING       PIC X(5).
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESS-CREATED-TS            PIC X(26).
           05  RESS-SURVEYOR-REF          PIC X(12).
           05  RESS-FILLER          PIC X(23).
