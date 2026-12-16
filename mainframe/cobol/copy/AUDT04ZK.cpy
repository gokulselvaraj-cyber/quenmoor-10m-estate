      * ==================================================================
      * COPYBOOK : AUDT04ZK - LEVANT TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT04ZK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(10).
           05  AUDT-BROKER-REF            PIC X(14).
           05  AUDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDT-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-TREATY-REF            PIC X(12).
           05  AUDT-COUNTRY-CODE          PIC X(2).
           05  AUDT-PERIL-CODE            PIC X(4).
           05  AUDT-CARGO-CLASS           PIC X(4).
           05  AUDT-APPROVED-FLAG         PIC X.
           05  AUDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDT-CANCELLED-FLAG        PIC X.
           05  AUDT-FILLER          PIC X(24).
