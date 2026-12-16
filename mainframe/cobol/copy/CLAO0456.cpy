      * ==================================================================
      * COPYBOOK : CLAO0456 - BALTIC OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO0456.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-BROKER-REF            PIC X(14).
           05  CLAO-CREATED-BY            PIC X(12).
           05  CLAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-TREATY-REF            PIC X(12).
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-PRIORITY              PIC S9(9) COMP.
           05  CLAO-FILLER          PIC X(34).
