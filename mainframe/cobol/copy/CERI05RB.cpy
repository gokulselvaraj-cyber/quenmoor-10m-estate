      * ==================================================================
      * COPYBOOK : CERI05RB - APAC1INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI05RB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(16).
           05  CERI-CREATED-BY            PIC X(12).
           05  CERI-LINE-COUNT            PIC S9(9) COMP.
           05  CERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERI-CONTACT-EMAIL         PIC X(80).
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-REMARKS               PIC X(120).
           05  CERI-COUNTRY-CODE          PIC X(2).
           05  CERI-UPDATED-TS            PIC X(26).
           05  CERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERI-PORT-OF-DISCHARGE     PIC X(5).
           05  CERI-CANCELLED-FLAG        PIC X.
           05  CERI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERI-FILLER          PIC X(39).
