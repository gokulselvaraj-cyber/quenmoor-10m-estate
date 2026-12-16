      * ==================================================================
      * COPYBOOK : CERB011B - EMEA BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB011B.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(12).
           05  CERB-SURVEYOR-REF          PIC X(12).
           05  CERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERB-INSURED-NAME          PIC X(60).
           05  CERB-PERIL-CODE            PIC X(4).
           05  CERB-TREATY-REF            PIC X(12).
           05  CERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERB-CREATED-BY            PIC X(12).
           05  CERB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERB-COUNTRY-CODE          PIC X(2).
           05  CERB-FILLER          PIC X(39).
