      * ==================================================================
      * COPYBOOK : MANB060Z - APAC1BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB060Z.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(16).
           05  MANB-UPDATED-TS            PIC X(26).
           05  MANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANB-COUNTRY-CODE          PIC X(2).
           05  MANB-VOYAGE-REF            PIC X(16).
           05  MANB-CURRENCY-CODE         PIC X(3).
           05  MANB-INSURED-NAME          PIC X(60).
           05  MANB-QUANTITY              PIC S9(9) COMP.
           05  MANB-PRIORITY              PIC S9(9) COMP.
           05  MANB-CARGO-CLASS           PIC X(4).
           05  MANB-LIEN-FLAG             PIC X.
           05  MANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANB-FILLER          PIC X(27).
