      * ==================================================================
      * COPYBOOK : LIMO074E - NORDIC1OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO074E.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(12).
           05  LIMO-CREATED-BY            PIC X(12).
           05  LIMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMO-CARGO-CLASS           PIC X(4).
           05  LIMO-PERIL-CODE            PIC X(4).
           05  LIMO-APPROVED-FLAG         PIC X.
           05  LIMO-VOYAGE-REF            PIC X(16).
           05  LIMO-SURVEYOR-REF          PIC X(12).
           05  LIMO-FILLER          PIC X(30).
