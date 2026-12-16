      * ==================================================================
      * COPYBOOK : ACCR06LY - AMER1REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR06LY.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(10).
           05  ACCR-QUANTITY              PIC S9(9) COMP.
           05  ACCR-VESSEL-NAME           PIC X(40).
           05  ACCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCR-EFFECTIVE-DATE        PIC 9(8).
           05  ACCR-EFFECTIVE-DATE-R REDEFINES ACCR-EFFECTIVE-DATE.
               10  ACCR-YYYY  PIC 9(4).
               10  ACCR-MM    PIC 99.
               10  ACCR-DD    PIC 99.
           05  ACCR-LIEN-FLAG             PIC X.
           05  ACCR-BROKER-REF            PIC X(14).
           05  ACCR-INSURED-NAME          PIC X(60).
           05  ACCR-EXPIRY-DATE           PIC 9(8).
           05  ACCR-EXPIRY-DATE-R REDEFINES ACCR-EXPIRY-DATE.
               10  ACCR-YYYY  PIC 9(4).
               10  ACCR-MM    PIC 99.
               10  ACCR-DD    PIC 99.
           05  ACCR-FILLER          PIC X(38).
