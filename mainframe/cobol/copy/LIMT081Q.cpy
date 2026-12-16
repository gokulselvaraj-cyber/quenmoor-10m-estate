      * ==================================================================
      * COPYBOOK : LIMT081Q - GULF1TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT081Q.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(10).
           05  LIMT-TREATY-REF            PIC X(12).
           05  LIMT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMT-PRIORITY              PIC S9(9) COMP.
           05  LIMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMT-PORT-OF-LOADING       PIC X(5).
           05  LIMT-CREATED-TS            PIC X(26).
           05  LIMT-BROKER-REF            PIC X(14).
           05  LIMT-CURRENCY-CODE         PIC X(3).
           05  LIMT-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMT-FILLER          PIC X(30).
