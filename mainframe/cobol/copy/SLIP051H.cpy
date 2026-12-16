      * ==================================================================
      * COPYBOOK : SLIP051H - EMEA1PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP051H.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(12).
           05  SLIP-SURVEYOR-REF          PIC X(12).
           05  SLIP-INSURED-NAME          PIC X(60).
           05  SLIP-VESSEL-NAME           PIC X(40).
           05  SLIP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIP-COUNTRY-CODE          PIC X(2).
           05  SLIP-CREATED-TS            PIC X(26).
           05  SLIP-VOYAGE-REF            PIC X(16).
           05  SLIP-REMARKS               PIC X(120).
           05  SLIP-FILLER          PIC X(21).
