      * ==================================================================
      * COPYBOOK : HOLT086B - GULF1TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT086B.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(12).
           05  HOLT-QUANTITY              PIC S9(9) COMP.
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-CARGO-CLASS           PIC X(4).
           05  HOLT-STATUS-CODE           PIC X(3).
           05  HOLT-LIEN-FLAG             PIC X.
           05  HOLT-BROKER-REF            PIC X(14).
           05  HOLT-CANCELLED-FLAG        PIC X.
           05  HOLT-UPDATED-TS            PIC X(26).
           05  HOLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLT-TREATY-REF            PIC X(12).
           05  HOLT-SURVEYOR-REF          PIC X(12).
           05  HOLT-FILLER          PIC X(27).
