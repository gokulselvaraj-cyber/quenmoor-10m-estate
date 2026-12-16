      * ==================================================================
      * COPYBOOK : BINI04ZS - LEVANT INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI04ZS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(10).
           05  BINI-CREATED-BY            PIC X(12).
           05  BINI-REMARKS               PIC X(120).
           05  BINI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINI-BROKER-REF            PIC X(14).
           05  BINI-UPDATED-TS            PIC X(26).
           05  BINI-EXPIRY-DATE           PIC 9(8).
           05  BINI-EXPIRY-DATE-R REDEFINES BINI-EXPIRY-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-PRIORITY              PIC S9(9) COMP.
           05  BINI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINI-SETTLEMENT-DATE       PIC 9(8).
           05  BINI-SETTLEMENT-DATE-R REDEFINES BINI-SETTLEMENT-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-STATUS-CODE           PIC X(3).
           05  BINI-FILLER          PIC X(32).
