      * ==================================================================
      * COPYBOOK : COMP01MU - APAC PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP01MU.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(12).
           05  COMP-PERIL-CODE            PIC X(4).
           05  COMP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMP-COUNTRY-CODE          PIC X(2).
           05  COMP-PORT-OF-DISCHARGE     PIC X(5).
           05  COMP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMP-LINE-COUNT            PIC S9(9) COMP.
           05  COMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMP-FILLER          PIC X(22).
