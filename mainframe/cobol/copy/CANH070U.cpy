      * ==================================================================
      * COPYBOOK : CANH070U - NORDIC1HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH070U.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(10).
           05  CANH-SETTLEMENT-DATE       PIC 9(8).
           05  CANH-SETTLEMENT-DATE-R REDEFINES CANH-SETTLEMENT-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-VESSEL-NAME           PIC X(40).
           05  CANH-PRIORITY              PIC S9(9) COMP.
           05  CANH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANH-INSURED-NAME          PIC X(60).
           05  CANH-LIEN-FLAG             PIC X.
           05  CANH-PORT-OF-LOADING       PIC X(5).
           05  CANH-APPROVED-FLAG         PIC X.
           05  CANH-CANCELLED-FLAG        PIC X.
           05  CANH-TREATY-REF            PIC X(12).
           05  CANH-EFFECTIVE-DATE        PIC 9(8).
           05  CANH-EFFECTIVE-DATE-R REDEFINES CANH-EFFECTIVE-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-STATUS-CODE           PIC X(3).
           05  CANH-FILLER          PIC X(22).
