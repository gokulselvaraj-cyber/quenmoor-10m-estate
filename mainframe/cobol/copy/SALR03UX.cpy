      * ==================================================================
      * COPYBOOK : SALR03UX - GULF REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR03UX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(10).
           05  SALR-EXPIRY-DATE           PIC 9(8).
           05  SALR-EXPIRY-DATE-R REDEFINES SALR-EXPIRY-DATE.
               10  SALR-YYYY  PIC 9(4).
               10  SALR-MM    PIC 99.
               10  SALR-DD    PIC 99.
           05  SALR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALR-TREATY-REF            PIC X(12).
           05  SALR-APPROVED-FLAG         PIC X.
           05  SALR-LINE-COUNT            PIC S9(9) COMP.
           05  SALR-VOYAGE-REF            PIC X(16).
           05  SALR-QUANTITY              PIC S9(9) COMP.
           05  SALR-CONTACT-EMAIL         PIC X(80).
           05  SALR-INSURED-NAME          PIC X(60).
           05  SALR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALR-CURRENCY-CODE         PIC X(3).
           05  SALR-FILLER          PIC X(25).
