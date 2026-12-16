      * ==================================================================
      * COPYBOOK : DEPT04XL - LEVANT TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT04XL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(12).
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-BROKER-REF            PIC X(14).
           05  DEPT-CONTACT-EMAIL         PIC X(80).
           05  DEPT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-STATUS-CODE           PIC X(3).
           05  DEPT-UPDATED-TS            PIC X(26).
           05  DEPT-CREATED-TS            PIC X(26).
           05  DEPT-PERIL-CODE            PIC X(4).
           05  DEPT-LINE-COUNT            PIC S9(9) COMP.
           05  DEPT-SETTLEMENT-DATE       PIC 9(8).
           05  DEPT-SETTLEMENT-DATE-R REDEFINES DEPT-SETTLEMENT-DATE.
               10  DEPT-YYYY  PIC 9(4).
               10  DEPT-MM    PIC 99.
               10  DEPT-DD    PIC 99.
           05  DEPT-FILLER          PIC X(25).
