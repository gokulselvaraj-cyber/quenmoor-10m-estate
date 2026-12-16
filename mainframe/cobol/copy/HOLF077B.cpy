      * ==================================================================
      * COPYBOOK : HOLF077B - NORDIC1FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF077B.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(16).
           05  HOLF-CARGO-CLASS           PIC X(4).
           05  HOLF-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLF-REMARKS               PIC X(120).
           05  HOLF-BROKER-REF            PIC X(14).
           05  HOLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLF-SURVEYOR-REF          PIC X(12).
           05  HOLF-INSURED-NAME          PIC X(60).
           05  HOLF-STATUS-CODE           PIC X(3).
           05  HOLF-FILLER          PIC X(39).
