      * ==================================================================
      * COPYBOOK : INSS03D4 - GULF STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS03D4.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-LINE-COUNT            PIC S9(9) COMP.
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-STATUS-CODE           PIC X(3).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-BROKER-REF            PIC X(14).
           05  INSS-FILLER          PIC X(32).
