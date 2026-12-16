      * ==================================================================
      * COPYBOOK : CANI0106 - EMEA INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI0106.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(12).
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANI-UPDATED-TS            PIC X(26).
           05  CANI-LIEN-FLAG             PIC X.
           05  CANI-SETTLEMENT-DATE       PIC 9(8).
           05  CANI-SETTLEMENT-DATE-R REDEFINES CANI-SETTLEMENT-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANI-CREATED-TS            PIC X(26).
           05  CANI-REMARKS               PIC X(120).
           05  CANI-PERIL-CODE            PIC X(4).
           05  CANI-PRIORITY              PIC S9(9) COMP.
           05  CANI-INSURED-NAME          PIC X(60).
           05  CANI-FILLER          PIC X(22).
