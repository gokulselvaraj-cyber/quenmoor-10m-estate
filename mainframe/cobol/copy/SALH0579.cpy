      * ==================================================================
      * COPYBOOK : SALH0579 - EMEA1HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH0579.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(12).
           05  SALH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALH-VESSEL-NAME           PIC X(40).
           05  SALH-INSURED-NAME          PIC X(60).
           05  SALH-CONTACT-EMAIL         PIC X(80).
           05  SALH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALH-QUANTITY              PIC S9(9) COMP.
           05  SALH-REMARKS               PIC X(120).
           05  SALH-VOYAGE-REF            PIC X(16).
           05  SALH-EFFECTIVE-DATE        PIC 9(8).
           05  SALH-EFFECTIVE-DATE-R REDEFINES SALH-EFFECTIVE-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-CANCELLED-FLAG        PIC X.
           05  SALH-APPROVED-FLAG         PIC X.
           05  SALH-CURRENCY-CODE         PIC X(3).
           05  SALH-FILLER          PIC X(37).
