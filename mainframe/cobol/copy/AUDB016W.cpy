      * ==================================================================
      * COPYBOOK : AUDB016W - APAC BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB016W.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(16).
           05  AUDB-CARGO-CLASS           PIC X(4).
           05  AUDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-VOYAGE-REF            PIC X(16).
           05  AUDB-PERIL-CODE            PIC X(4).
           05  AUDB-COUNTRY-CODE          PIC X(2).
           05  AUDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-VESSEL-NAME           PIC X(40).
           05  AUDB-CANCELLED-FLAG        PIC X.
           05  AUDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDB-FILLER          PIC X(24).
