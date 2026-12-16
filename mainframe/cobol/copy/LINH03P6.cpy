      * ==================================================================
      * COPYBOOK : LINH03P6 - GULF HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH03P6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(16).
           05  LINH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINH-VOYAGE-REF            PIC X(16).
           05  LINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINH-CREATED-TS            PIC X(26).
           05  LINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINH-CURRENCY-CODE         PIC X(3).
           05  LINH-SURVEYOR-REF          PIC X(12).
           05  LINH-LIEN-FLAG             PIC X.
           05  LINH-PORT-OF-LOADING       PIC X(5).
           05  LINH-STATUS-CODE           PIC X(3).
           05  LINH-CARGO-CLASS           PIC X(4).
           05  LINH-FILLER          PIC X(34).
