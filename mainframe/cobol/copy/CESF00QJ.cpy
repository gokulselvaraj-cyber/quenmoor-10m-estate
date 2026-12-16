      * ==================================================================
      * COPYBOOK : CESF00QJ - EMEA FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF00QJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(10).
           05  CESF-SURVEYOR-REF          PIC X(12).
           05  CESF-CREATED-BY            PIC X(12).
           05  CESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESF-CREATED-TS            PIC X(26).
           05  CESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESF-TREATY-REF            PIC X(12).
           05  CESF-CANCELLED-FLAG        PIC X.
           05  CESF-FILLER          PIC X(35).
