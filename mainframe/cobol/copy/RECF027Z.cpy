      * ==================================================================
      * COPYBOOK : RECF027Z - AMER FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF027Z.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-CREATED-TS            PIC X(26).
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECF-EFFECTIVE-DATE        PIC 9(8).
           05  RECF-EFFECTIVE-DATE-R REDEFINES RECF-EFFECTIVE-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-VESSEL-NAME           PIC X(40).
           05  RECF-FILLER          PIC X(39).
