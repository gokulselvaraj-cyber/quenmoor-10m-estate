      * ==================================================================
      * COPYBOOK : COMM03PU - GULF MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM03PU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(12).
           05  COMM-QUANTITY              PIC S9(9) COMP.
           05  COMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMM-COUNTRY-CODE          PIC X(2).
           05  COMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMM-TREATY-REF            PIC X(12).
           05  COMM-VOYAGE-REF            PIC X(16).
           05  COMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMM-SETTLEMENT-DATE       PIC 9(8).
           05  COMM-SETTLEMENT-DATE-R REDEFINES COMM-SETTLEMENT-DATE.
               10  COMM-YYYY  PIC 9(4).
               10  COMM-MM    PIC 99.
               10  COMM-DD    PIC 99.
           05  COMM-FILLER          PIC X(34).
