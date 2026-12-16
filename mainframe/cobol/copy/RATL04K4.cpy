      * ==================================================================
      * COPYBOOK : RATL04K4 - LEVANT LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL04K4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-CURRENCY-CODE         PIC X(3).
           05  RATL-LIEN-FLAG             PIC X.
           05  RATL-TREATY-REF            PIC X(12).
           05  RATL-STATUS-CODE           PIC X(3).
           05  RATL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-UPDATED-TS            PIC X(26).
           05  RATL-FILLER          PIC X(20).
