      * ==================================================================
      * COPYBOOK : RATS05KS - APAC1STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS05KS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(12).
           05  RATS-PERIL-CODE            PIC X(4).
           05  RATS-CREATED-BY            PIC X(12).
           05  RATS-COUNTRY-CODE          PIC X(2).
           05  RATS-BROKER-REF            PIC X(14).
           05  RATS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATS-TREATY-REF            PIC X(12).
           05  RATS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATS-CONTACT-EMAIL         PIC X(80).
           05  RATS-FILLER          PIC X(20).
