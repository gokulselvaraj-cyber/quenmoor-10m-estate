      * ==================================================================
      * COPYBOOK : AUDM01Z8 - AMER MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM01Z8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(12).
           05  AUDM-QUANTITY              PIC S9(9) COMP.
           05  AUDM-CREATED-TS            PIC X(26).
           05  AUDM-PRIORITY              PIC S9(9) COMP.
           05  AUDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDM-CANCELLED-FLAG        PIC X.
           05  AUDM-VESSEL-NAME           PIC X(40).
           05  AUDM-CURRENCY-CODE         PIC X(3).
           05  AUDM-REMARKS               PIC X(120).
           05  AUDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDM-CREATED-BY            PIC X(12).
           05  AUDM-CARGO-CLASS           PIC X(4).
           05  AUDM-STATUS-CODE           PIC X(3).
           05  AUDM-FILLER          PIC X(36).
