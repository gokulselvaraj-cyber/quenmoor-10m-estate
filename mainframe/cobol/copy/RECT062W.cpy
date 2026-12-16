      * ==================================================================
      * COPYBOOK : RECT062W - APAC1TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT062W.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(12).
           05  RECT-LINE-COUNT            PIC S9(9) COMP.
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECT-CARGO-CLASS           PIC X(4).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-CONTACT-EMAIL         PIC X(80).
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-FILLER          PIC X(24).
