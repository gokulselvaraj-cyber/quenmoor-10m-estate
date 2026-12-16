      * ==================================================================
      * COPYBOOK : INCO04DP - BALTIC OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO04DP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(10).
           05  INCO-LINE-COUNT            PIC S9(9) COMP.
           05  INCO-APPROVED-FLAG         PIC X.
           05  INCO-CURRENCY-CODE         PIC X(3).
           05  INCO-STATUS-CODE           PIC X(3).
           05  INCO-CARGO-CLASS           PIC X(4).
           05  INCO-LIEN-FLAG             PIC X.
           05  INCO-SETTLEMENT-DATE       PIC 9(8).
           05  INCO-SETTLEMENT-DATE-R REDEFINES INCO-SETTLEMENT-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-FILLER          PIC X(29).
