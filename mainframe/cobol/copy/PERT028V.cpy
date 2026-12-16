      * ==================================================================
      * COPYBOOK : PERT028V - NORDIC TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT028V.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(16).
           05  PERT-UPDATED-TS            PIC X(26).
           05  PERT-LINE-COUNT            PIC S9(9) COMP.
           05  PERT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERT-STATUS-CODE           PIC X(3).
           05  PERT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERT-COUNTRY-CODE          PIC X(2).
           05  PERT-VESSEL-NAME           PIC X(40).
           05  PERT-FILLER          PIC X(23).
