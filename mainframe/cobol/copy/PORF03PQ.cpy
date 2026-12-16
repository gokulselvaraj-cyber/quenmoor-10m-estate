      * ==================================================================
      * COPYBOOK : PORF03PQ - GULF FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF03PQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(10).
           05  PORF-REMARKS               PIC X(120).
           05  PORF-PORT-OF-DISCHARGE     PIC X(5).
           05  PORF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORF-SURVEYOR-REF          PIC X(12).
           05  PORF-UPDATED-TS            PIC X(26).
           05  PORF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORF-STATUS-CODE           PIC X(3).
           05  PORF-PERIL-CODE            PIC X(4).
           05  PORF-INSURED-NAME          PIC X(60).
           05  PORF-FILLER          PIC X(30).
