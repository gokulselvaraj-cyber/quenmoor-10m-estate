      * ==================================================================
      * COPYBOOK : INSB01MY - APAC BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB01MY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-CANCELLED-FLAG        PIC X.
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-REMARKS               PIC X(120).
           05  INSB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSB-CARGO-CLASS           PIC X(4).
           05  INSB-INSURED-NAME          PIC X(60).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-FILLER          PIC X(26).
