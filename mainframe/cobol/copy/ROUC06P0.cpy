      * ==================================================================
      * COPYBOOK : ROUC06P0 - NORDIC1CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC06P0.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(16).
           05  ROUC-APPROVED-FLAG         PIC X.
           05  ROUC-STATUS-CODE           PIC X(3).
           05  ROUC-VOYAGE-REF            PIC X(16).
           05  ROUC-SURVEYOR-REF          PIC X(12).
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUC-LINE-COUNT            PIC S9(9) COMP.
           05  ROUC-PORT-OF-LOADING       PIC X(5).
           05  ROUC-FILLER          PIC X(28).
