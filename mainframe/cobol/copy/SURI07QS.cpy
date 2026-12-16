      * ==================================================================
      * COPYBOOK : SURI07QS - IBERIA1INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI07QS.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(10).
           05  SURI-UPDATED-TS            PIC X(26).
           05  SURI-LINE-COUNT            PIC S9(9) COMP.
           05  SURI-CANCELLED-FLAG        PIC X.
           05  SURI-CREATED-TS            PIC X(26).
           05  SURI-BROKER-REF            PIC X(14).
           05  SURI-REMARKS               PIC X(120).
           05  SURI-CARGO-CLASS           PIC X(4).
           05  SURI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURI-PERIL-CODE            PIC X(4).
           05  SURI-PRIORITY              PIC S9(9) COMP.
           05  SURI-FILLER          PIC X(20).
