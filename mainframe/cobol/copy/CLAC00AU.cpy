      * ==================================================================
      * COPYBOOK : CLAC00AU - CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC00AU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-LINE-COUNT            PIC S9(9) COMP.
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-CREATED-TS            PIC X(26).
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-FILLER          PIC X(22).
