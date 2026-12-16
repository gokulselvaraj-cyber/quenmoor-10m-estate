      * ==================================================================
      * COPYBOOK : RATL0684 - AMER1LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL0684.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-VOYAGE-REF            PIC X(16).
           05  RATL-PERIL-CODE            PIC X(4).
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-REMARKS               PIC X(120).
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-UPDATED-TS            PIC X(26).
           05  RATL-CANCELLED-FLAG        PIC X.
           05  RATL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-COUNTRY-CODE          PIC X(2).
           05  RATL-FILLER          PIC X(20).
