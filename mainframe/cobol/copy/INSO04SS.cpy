      * ==================================================================
      * COPYBOOK : INSO04SS - LEVANT OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO04SS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-UPDATED-TS            PIC X(26).
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-FILLER          PIC X(20).
