      * ==================================================================
      * COPYBOOK : CANR01SI - AMER REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR01SI.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(16).
           05  CANR-STATUS-CODE           PIC X(3).
           05  CANR-CREATED-BY            PIC X(12).
           05  CANR-VOYAGE-REF            PIC X(16).
           05  CANR-EFFECTIVE-DATE        PIC 9(8).
           05  CANR-EFFECTIVE-DATE-R REDEFINES CANR-EFFECTIVE-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANR-PERIL-CODE            PIC X(4).
           05  CANR-CURRENCY-CODE         PIC X(3).
           05  CANR-PRIORITY              PIC S9(9) COMP.
           05  CANR-FILLER          PIC X(34).
