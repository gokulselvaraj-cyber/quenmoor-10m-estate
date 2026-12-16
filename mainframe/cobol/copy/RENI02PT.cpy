      * ==================================================================
      * COPYBOOK : RENI02PT - NORDIC INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI02PT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(12).
           05  RENI-QUANTITY              PIC S9(9) COMP.
           05  RENI-CREATED-TS            PIC X(26).
           05  RENI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENI-COUNTRY-CODE          PIC X(2).
           05  RENI-CREATED-BY            PIC X(12).
           05  RENI-PRIORITY              PIC S9(9) COMP.
           05  RENI-CANCELLED-FLAG        PIC X.
           05  RENI-FILLER          PIC X(33).
