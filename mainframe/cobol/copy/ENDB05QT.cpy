      * ==================================================================
      * COPYBOOK : ENDB05QT - APAC1BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB05QT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(10).
           05  ENDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDB-TREATY-REF            PIC X(12).
           05  ENDB-INSURED-NAME          PIC X(60).
           05  ENDB-PERIL-CODE            PIC X(4).
           05  ENDB-CONTACT-EMAIL         PIC X(80).
           05  ENDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDB-FILLER          PIC X(21).
