      * ==================================================================
      * COPYBOOK : HOLF01NB - APAC FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF01NB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(10).
           05  HOLF-INSURED-NAME          PIC X(60).
           05  HOLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLF-BROKER-REF            PIC X(14).
           05  HOLF-SURVEYOR-REF          PIC X(12).
           05  HOLF-VESSEL-NAME           PIC X(40).
           05  HOLF-UPDATED-TS            PIC X(26).
           05  HOLF-LINE-COUNT            PIC S9(9) COMP.
           05  HOLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLF-QUANTITY              PIC S9(9) COMP.
           05  HOLF-REMARKS               PIC X(120).
           05  HOLF-FILLER          PIC X(39).
