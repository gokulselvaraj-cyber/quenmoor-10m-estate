      * ==================================================================
      * COPYBOOK : RESH05UJ - APAC1HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH05UJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(12).
           05  RESH-LIEN-FLAG             PIC X.
           05  RESH-PERIL-CODE            PIC X(4).
           05  RESH-CREATED-BY            PIC X(12).
           05  RESH-CARGO-CLASS           PIC X(4).
           05  RESH-VESSEL-NAME           PIC X(40).
           05  RESH-APPROVED-FLAG         PIC X.
           05  RESH-INSURED-NAME          PIC X(60).
           05  RESH-CURRENCY-CODE         PIC X(3).
           05  RESH-FILLER          PIC X(35).
