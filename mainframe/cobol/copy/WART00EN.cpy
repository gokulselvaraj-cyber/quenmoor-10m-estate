      * ==================================================================
      * COPYBOOK : WART00EN - TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART00EN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(16).
           05  WART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WART-QUANTITY              PIC S9(9) COMP.
           05  WART-PORT-OF-DISCHARGE     PIC X(5).
           05  WART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WART-UPDATED-TS            PIC X(26).
           05  WART-BROKER-REF            PIC X(14).
           05  WART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WART-LINE-COUNT            PIC S9(9) COMP.
           05  WART-STATUS-CODE           PIC X(3).
           05  WART-PERIL-CODE            PIC X(4).
           05  WART-FILLER          PIC X(39).
