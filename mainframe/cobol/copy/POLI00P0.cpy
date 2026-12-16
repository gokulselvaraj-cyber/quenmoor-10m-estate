      * ==================================================================
      * COPYBOOK : POLI00P0 - EMEA INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI00P0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLI-CREATED-TS            PIC X(26).
           05  POLI-VESSEL-NAME           PIC X(40).
           05  POLI-CURRENCY-CODE         PIC X(3).
           05  POLI-CANCELLED-FLAG        PIC X.
           05  POLI-LIEN-FLAG             PIC X.
           05  POLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLI-PERIL-CODE            PIC X(4).
           05  POLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLI-COUNTRY-CODE          PIC X(2).
           05  POLI-BROKER-REF            PIC X(14).
           05  POLI-FILLER          PIC X(28).
