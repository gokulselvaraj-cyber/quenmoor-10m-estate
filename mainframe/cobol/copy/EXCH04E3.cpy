      * ==================================================================
      * COPYBOOK : EXCH04E3 - BALTIC HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH04E3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-CREATED-TS            PIC X(26).
           05  EXCH-STATUS-CODE           PIC X(3).
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-LINE-COUNT            PIC S9(9) COMP.
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-FILLER          PIC X(19).
