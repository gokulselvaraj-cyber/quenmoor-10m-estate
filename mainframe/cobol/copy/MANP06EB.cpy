      * ==================================================================
      * COPYBOOK : MANP06EB - AMER1PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP06EB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(16).
           05  MANP-PERIL-CODE            PIC X(4).
           05  MANP-BROKER-REF            PIC X(14).
           05  MANP-UPDATED-TS            PIC X(26).
           05  MANP-CANCELLED-FLAG        PIC X.
           05  MANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANP-VOYAGE-REF            PIC X(16).
           05  MANP-CONTACT-EMAIL         PIC X(80).
           05  MANP-PRIORITY              PIC S9(9) COMP.
           05  MANP-FILLER          PIC X(27).
