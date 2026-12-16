      * ==================================================================
      * COPYBOOK : INSB046F - BALTIC BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB046F.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSB-CARGO-CLASS           PIC X(4).
           05  INSB-CANCELLED-FLAG        PIC X.
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-FILLER          PIC X(31).
