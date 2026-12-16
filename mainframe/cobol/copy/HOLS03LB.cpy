      * ==================================================================
      * COPYBOOK : HOLS03LB - GULF STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS03LB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(10).
           05  HOLS-EXPIRY-DATE           PIC 9(8).
           05  HOLS-EXPIRY-DATE-R REDEFINES HOLS-EXPIRY-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLS-LINE-COUNT            PIC S9(9) COMP.
           05  HOLS-STATUS-CODE           PIC X(3).
           05  HOLS-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLS-PERIL-CODE            PIC X(4).
           05  HOLS-UPDATED-TS            PIC X(26).
           05  HOLS-VESSEL-NAME           PIC X(40).
           05  HOLS-BROKER-REF            PIC X(14).
           05  HOLS-CREATED-TS            PIC X(26).
           05  HOLS-FILLER          PIC X(39).
