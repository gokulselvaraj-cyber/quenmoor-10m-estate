      * ==================================================================
      * COPYBOOK : HOLI043N - BALTIC INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI043N.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(16).
           05  HOLI-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLI-REMARKS               PIC X(120).
           05  HOLI-UPDATED-TS            PIC X(26).
           05  HOLI-CONTACT-EMAIL         PIC X(80).
           05  HOLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLI-PORT-OF-LOADING       PIC X(5).
           05  HOLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLI-PERIL-CODE            PIC X(4).
           05  HOLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-FILLER          PIC X(27).
