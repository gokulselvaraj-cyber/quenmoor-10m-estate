      * ==================================================================
      * COPYBOOK : INVF05VR - APAC1FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF05VR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(12).
           05  INVF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVF-LIEN-FLAG             PIC X.
           05  INVF-QUANTITY              PIC S9(9) COMP.
           05  INVF-PRIORITY              PIC S9(9) COMP.
           05  INVF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVF-VESSEL-NAME           PIC X(40).
           05  INVF-EXPIRY-DATE           PIC 9(8).
           05  INVF-EXPIRY-DATE-R REDEFINES INVF-EXPIRY-DATE.
               10  INVF-YYYY  PIC 9(4).
               10  INVF-MM    PIC 99.
               10  INVF-DD    PIC 99.
           05  INVF-PERIL-CODE            PIC X(4).
           05  INVF-APPROVED-FLAG         PIC X.
           05  INVF-CANCELLED-FLAG        PIC X.
           05  INVF-BROKER-REF            PIC X(14).
           05  INVF-REMARKS               PIC X(120).
           05  INVF-FILLER          PIC X(31).
