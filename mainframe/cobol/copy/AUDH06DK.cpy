      * ==================================================================
      * COPYBOOK : AUDH06DK - AMER1HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH06DK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(16).
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-CREATED-TS            PIC X(26).
           05  AUDH-STATUS-CODE           PIC X(3).
           05  AUDH-UPDATED-TS            PIC X(26).
           05  AUDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-CURRENCY-CODE         PIC X(3).
           05  AUDH-CREATED-BY            PIC X(12).
           05  AUDH-FILLER          PIC X(24).
