      * ==================================================================
      * COPYBOOK : CLAI073U - NORDIC1INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI073U.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(16).
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-PRIORITY              PIC S9(9) COMP.
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-CARGO-CLASS           PIC X(4).
           05  CLAI-CANCELLED-FLAG        PIC X.
           05  CLAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-FILLER          PIC X(34).
