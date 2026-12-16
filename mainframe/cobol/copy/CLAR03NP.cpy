      * ==================================================================
      * COPYBOOK : CLAR03NP - GULF REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR03NP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-SETTLEMENT-DATE       PIC 9(8).
           05  CLAR-SETTLEMENT-DATE-R REDEFINES CLAR-SETTLEMENT-DATE.
               10  CLAR-YYYY  PIC 9(4).
               10  CLAR-MM    PIC 99.
               10  CLAR-DD    PIC 99.
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-SURVEYOR-REF          PIC X(12).
           05  CLAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-PERIL-CODE            PIC X(4).
           05  CLAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAR-FILLER          PIC X(29).
