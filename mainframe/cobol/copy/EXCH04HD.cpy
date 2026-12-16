      * ==================================================================
      * COPYBOOK : EXCH04HD - LEVANT HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH04HD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-LINE-COUNT            PIC S9(9) COMP.
           05  EXCH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-UPDATED-TS            PIC X(26).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-FILLER          PIC X(17).
