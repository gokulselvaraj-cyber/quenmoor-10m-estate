      * ==================================================================
      * COPYBOOK : DEPT06LL - AMER1TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT06LL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(16).
           05  DEPT-CARGO-CLASS           PIC X(4).
           05  DEPT-TREATY-REF            PIC X(12).
           05  DEPT-PERIL-CODE            PIC X(4).
           05  DEPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-VESSEL-NAME           PIC X(40).
           05  DEPT-STATUS-CODE           PIC X(3).
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-CANCELLED-FLAG        PIC X.
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-EXPIRY-DATE           PIC 9(8).
           05  DEPT-EXPIRY-DATE-R REDEFINES DEPT-EXPIRY-DATE.
               10  DEPT-YYYY  PIC 9(4).
               10  DEPT-MM    PIC 99.
               10  DEPT-DD    PIC 99.
           05  DEPT-LINE-COUNT            PIC S9(9) COMP.
           05  DEPT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPT-FILLER          PIC X(25).
