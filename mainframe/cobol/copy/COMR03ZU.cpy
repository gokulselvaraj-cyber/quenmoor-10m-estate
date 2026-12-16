      * ==================================================================
      * COPYBOOK : COMR03ZU - BALTIC REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR03ZU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(10).
           05  COMR-CARGO-CLASS           PIC X(4).
           05  COMR-APPROVED-FLAG         PIC X.
           05  COMR-SETTLEMENT-DATE       PIC 9(8).
           05  COMR-SETTLEMENT-DATE-R REDEFINES COMR-SETTLEMENT-DATE.
               10  COMR-YYYY  PIC 9(4).
               10  COMR-MM    PIC 99.
               10  COMR-DD    PIC 99.
           05  COMR-VOYAGE-REF            PIC X(16).
           05  COMR-UPDATED-TS            PIC X(26).
           05  COMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMR-REMARKS               PIC X(120).
           05  COMR-VESSEL-NAME           PIC X(40).
           05  COMR-CONTACT-EMAIL         PIC X(80).
           05  COMR-CANCELLED-FLAG        PIC X.
           05  COMR-FILLER          PIC X(34).
