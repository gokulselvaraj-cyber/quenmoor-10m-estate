      * ==================================================================
      * COPYBOOK : RECI03KB - GULF INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI03KB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(10).
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECI-PERIL-CODE            PIC X(4).
           05  RECI-LINE-COUNT            PIC S9(9) COMP.
           05  RECI-CANCELLED-FLAG        PIC X.
           05  RECI-TREATY-REF            PIC X(12).
           05  RECI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-PORT-OF-LOADING       PIC X(5).
           05  RECI-FILLER          PIC X(27).
