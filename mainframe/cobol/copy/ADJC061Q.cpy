      * ==================================================================
      * COPYBOOK : ADJC061Q - APAC1CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC061Q.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(16).
           05  ADJC-SURVEYOR-REF          PIC X(12).
           05  ADJC-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJC-BROKER-REF            PIC X(14).
           05  ADJC-PERIL-CODE            PIC X(4).
           05  ADJC-APPROVED-FLAG         PIC X.
           05  ADJC-REMARKS               PIC X(120).
           05  ADJC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJC-FILLER          PIC X(30).
