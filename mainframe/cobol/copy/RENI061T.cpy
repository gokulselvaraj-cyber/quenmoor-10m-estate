      * ==================================================================
      * COPYBOOK : RENI061T - APAC1INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI061T.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(10).
           05  RENI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENI-BROKER-REF            PIC X(14).
           05  RENI-SURVEYOR-REF          PIC X(12).
           05  RENI-COUNTRY-CODE          PIC X(2).
           05  RENI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-PORT-OF-DISCHARGE     PIC X(5).
           05  RENI-STATUS-CODE           PIC X(3).
           05  RENI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-CARGO-CLASS           PIC X(4).
           05  RENI-FILLER          PIC X(33).
