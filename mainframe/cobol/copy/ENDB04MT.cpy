      * ==================================================================
      * COPYBOOK : ENDB04MT - LEVANT BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB04MT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(12).
           05  ENDB-SURVEYOR-REF          PIC X(12).
           05  ENDB-CREATED-BY            PIC X(12).
           05  ENDB-STATUS-CODE           PIC X(3).
           05  ENDB-CURRENCY-CODE         PIC X(3).
           05  ENDB-COUNTRY-CODE          PIC X(2).
           05  ENDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDB-PERIL-CODE            PIC X(4).
           05  ENDB-FILLER          PIC X(21).
