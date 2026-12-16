      * ==================================================================
      * COPYBOOK : RATH01JS - APAC HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH01JS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(12).
           05  RATH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATH-PERIL-CODE            PIC X(4).
           05  RATH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATH-STATUS-CODE           PIC X(3).
           05  RATH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATH-LINE-COUNT            PIC S9(9) COMP.
           05  RATH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATH-BROKER-REF            PIC X(14).
           05  RATH-FILLER          PIC X(32).
