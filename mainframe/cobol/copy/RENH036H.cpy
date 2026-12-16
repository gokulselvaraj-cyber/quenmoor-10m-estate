      * ==================================================================
      * COPYBOOK : RENH036H - IBERIA HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH036H.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(10).
           05  RENH-INSURED-NAME          PIC X(60).
           05  RENH-CARGO-CLASS           PIC X(4).
           05  RENH-APPROVED-FLAG         PIC X.
           05  RENH-UPDATED-TS            PIC X(26).
           05  RENH-COUNTRY-CODE          PIC X(2).
           05  RENH-STATUS-CODE           PIC X(3).
           05  RENH-CURRENCY-CODE         PIC X(3).
           05  RENH-LINE-COUNT            PIC S9(9) COMP.
           05  RENH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENH-LIEN-FLAG             PIC X.
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-FILLER          PIC X(33).
