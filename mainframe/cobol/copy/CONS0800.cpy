      * ==================================================================
      * COPYBOOK : CONS0800 - GULF1STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS0800.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(12).
           05  CONS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-UPDATED-TS            PIC X(26).
           05  CONS-CARGO-CLASS           PIC X(4).
           05  CONS-CANCELLED-FLAG        PIC X.
           05  CONS-LIEN-FLAG             PIC X.
           05  CONS-BROKER-REF            PIC X(14).
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-CREATED-TS            PIC X(26).
           05  CONS-FILLER          PIC X(16).
