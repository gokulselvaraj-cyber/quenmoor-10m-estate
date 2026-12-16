      * ==================================================================
      * COPYBOOK : LIMF022Q - AMER FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF022Q.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(16).
           05  LIMF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMF-VOYAGE-REF            PIC X(16).
           05  LIMF-EXPIRY-DATE           PIC 9(8).
           05  LIMF-EXPIRY-DATE-R REDEFINES LIMF-EXPIRY-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMF-SETTLEMENT-DATE       PIC 9(8).
           05  LIMF-SETTLEMENT-DATE-R REDEFINES LIMF-SETTLEMENT-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-CREATED-BY            PIC X(12).
           05  LIMF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMF-CREATED-TS            PIC X(26).
           05  LIMF-SURVEYOR-REF          PIC X(12).
           05  LIMF-REMARKS               PIC X(120).
           05  LIMF-FILLER          PIC X(18).
