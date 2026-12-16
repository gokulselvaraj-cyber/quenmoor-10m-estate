      * ==================================================================
      * COPYBOOK : ADJC04XQ - LEVANT CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC04XQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(12).
           05  ADJC-CURRENCY-CODE         PIC X(3).
           05  ADJC-PERIL-CODE            PIC X(4).
           05  ADJC-VOYAGE-REF            PIC X(16).
           05  ADJC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJC-STATUS-CODE           PIC X(3).
           05  ADJC-VESSEL-NAME           PIC X(40).
           05  ADJC-LINE-COUNT            PIC S9(9) COMP.
           05  ADJC-TREATY-REF            PIC X(12).
           05  ADJC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-FILLER          PIC X(30).
