      * ==================================================================
      * COPYBOOK : JOUT06D2 - AMER1TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT06D2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-QUANTITY              PIC S9(9) COMP.
           05  JOUT-VOYAGE-REF            PIC X(16).
           05  JOUT-LINE-COUNT            PIC S9(9) COMP.
           05  JOUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUT-COUNTRY-CODE          PIC X(2).
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUT-BROKER-REF            PIC X(14).
           05  JOUT-FILLER          PIC X(30).
