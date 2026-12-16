      * ==================================================================
      * COPYBOOK : HOLS031B - IBERIA STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS031B.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(16).
           05  HOLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLS-STATUS-CODE           PIC X(3).
           05  HOLS-PERIL-CODE            PIC X(4).
           05  HOLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLS-CURRENCY-CODE         PIC X(3).
           05  HOLS-CARGO-CLASS           PIC X(4).
           05  HOLS-QUANTITY              PIC S9(9) COMP.
           05  HOLS-SURVEYOR-REF          PIC X(12).
           05  HOLS-FILLER          PIC X(39).
