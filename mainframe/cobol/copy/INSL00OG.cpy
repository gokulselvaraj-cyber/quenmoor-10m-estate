      * ==================================================================
      * COPYBOOK : INSL00OG - EMEA LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL00OG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-PERIL-CODE            PIC X(4).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-CARGO-CLASS           PIC X(4).
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-CONTACT-EMAIL         PIC X(80).
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-FILLER          PIC X(32).
