      * ==================================================================
      * COPYBOOK : EXCL056F - EMEA1LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL056F.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-PRIORITY              PIC S9(9) COMP.
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-CARGO-CLASS           PIC X(4).
           05  EXCL-VESSEL-NAME           PIC X(40).
           05  EXCL-VOYAGE-REF            PIC X(16).
           05  EXCL-CANCELLED-FLAG        PIC X.
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCL-FILLER          PIC X(31).
