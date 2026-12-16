      * ==================================================================
      * COPYBOOK : QUOS03FE - GULF STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS03FE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-CREATED-BY            PIC X(12).
           05  QUOS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOS-UPDATED-TS            PIC X(26).
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-CURRENCY-CODE         PIC X(3).
           05  QUOS-CARGO-CLASS           PIC X(4).
           05  QUOS-REMARKS               PIC X(120).
           05  QUOS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOS-VESSEL-NAME           PIC X(40).
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-FILLER          PIC X(18).
