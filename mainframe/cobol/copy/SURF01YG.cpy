      * ==================================================================
      * COPYBOOK : SURF01YG - AMER FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF01YG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(10).
           05  SURF-CREATED-TS            PIC X(26).
           05  SURF-CARGO-CLASS           PIC X(4).
           05  SURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURF-COUNTRY-CODE          PIC X(2).
           05  SURF-REMARKS               PIC X(120).
           05  SURF-LINE-COUNT            PIC S9(9) COMP.
           05  SURF-UPDATED-TS            PIC X(26).
           05  SURF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURF-PRIORITY              PIC S9(9) COMP.
           05  SURF-STATUS-CODE           PIC X(3).
           05  SURF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURF-FILLER          PIC X(32).
