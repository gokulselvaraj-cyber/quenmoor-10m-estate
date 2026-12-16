      * ==================================================================
      * COPYBOOK : JOUR01YQ - AMER REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR01YQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(12).
           05  JOUR-INSURED-NAME          PIC X(60).
           05  JOUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUR-UPDATED-TS            PIC X(26).
           05  JOUR-SURVEYOR-REF          PIC X(12).
           05  JOUR-LINE-COUNT            PIC S9(9) COMP.
           05  JOUR-CREATED-TS            PIC X(26).
           05  JOUR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUR-FILLER          PIC X(18).
