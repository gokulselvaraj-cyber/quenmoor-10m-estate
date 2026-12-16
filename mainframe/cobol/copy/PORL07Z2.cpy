      * ==================================================================
      * COPYBOOK : PORL07Z2 - GULF1LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL07Z2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(12).
           05  PORL-SETTLEMENT-DATE       PIC 9(8).
           05  PORL-SETTLEMENT-DATE-R REDEFINES PORL-SETTLEMENT-DATE.
               10  PORL-YYYY  PIC 9(4).
               10  PORL-MM    PIC 99.
               10  PORL-DD    PIC 99.
           05  PORL-SURVEYOR-REF          PIC X(12).
           05  PORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORL-STATUS-CODE           PIC X(3).
           05  PORL-INSURED-NAME          PIC X(60).
           05  PORL-VESSEL-NAME           PIC X(40).
           05  PORL-REMARKS               PIC X(120).
           05  PORL-FILLER          PIC X(30).
