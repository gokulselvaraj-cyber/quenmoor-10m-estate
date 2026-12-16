      * ==================================================================
      * COPYBOOK : WARB01LZ - APAC BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB01LZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(10).
           05  WARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARB-SETTLEMENT-DATE       PIC 9(8).
           05  WARB-SETTLEMENT-DATE-R REDEFINES WARB-SETTLEMENT-DATE.
               10  WARB-YYYY  PIC 9(4).
               10  WARB-MM    PIC 99.
               10  WARB-DD    PIC 99.
           05  WARB-CREATED-TS            PIC X(26).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-REMARKS               PIC X(120).
           05  WARB-LIEN-FLAG             PIC X.
           05  WARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARB-QUANTITY              PIC S9(9) COMP.
           05  WARB-FILLER          PIC X(39).
