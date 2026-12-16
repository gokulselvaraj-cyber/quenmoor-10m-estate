      * ==================================================================
      * COPYBOOK : INSB02IF - NORDIC BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB02IF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(10).
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-CANCELLED-FLAG        PIC X.
           05  INSB-FILLER          PIC X(31).
