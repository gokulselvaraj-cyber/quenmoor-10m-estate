      * ==================================================================
      * COPYBOOK : LINH00D6 - HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH00D6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(10).
           05  LINH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINH-PORT-OF-DISCHARGE     PIC X(5).
           05  LINH-APPROVED-FLAG         PIC X.
           05  LINH-CARGO-CLASS           PIC X(4).
           05  LINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINH-UPDATED-TS            PIC X(26).
           05  LINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINH-CURRENCY-CODE         PIC X(3).
           05  LINH-FILLER          PIC X(34).
