      * ==================================================================
      * COPYBOOK : RECT01MW - APAC TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT01MW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(12).
           05  RECT-PORT-OF-LOADING       PIC X(5).
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECT-EXPIRY-DATE           PIC 9(8).
           05  RECT-EXPIRY-DATE-R REDEFINES RECT-EXPIRY-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-SETTLEMENT-DATE       PIC 9(8).
           05  RECT-SETTLEMENT-DATE-R REDEFINES RECT-SETTLEMENT-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(24).
