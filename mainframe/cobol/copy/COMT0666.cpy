      * ==================================================================
      * COPYBOOK : COMT0666 - AMER1TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT0666.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(16).
           05  COMT-VESSEL-NAME           PIC X(40).
           05  COMT-UPDATED-TS            PIC X(26).
           05  COMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMT-EXPIRY-DATE           PIC 9(8).
           05  COMT-EXPIRY-DATE-R REDEFINES COMT-EXPIRY-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-CARGO-CLASS           PIC X(4).
           05  COMT-STATUS-CODE           PIC X(3).
           05  COMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMT-FILLER          PIC X(22).
