      * ==================================================================
      * COPYBOOK : BINH088G - GULF1HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH088G.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(10).
           05  BINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINH-CANCELLED-FLAG        PIC X.
           05  BINH-CREATED-TS            PIC X(26).
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-QUANTITY              PIC S9(9) COMP.
           05  BINH-CREATED-BY            PIC X(12).
           05  BINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINH-REMARKS               PIC X(120).
           05  BINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINH-FILLER          PIC X(32).
