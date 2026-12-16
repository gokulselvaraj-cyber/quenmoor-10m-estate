      * ==================================================================
      * COPYBOOK : RECC05R8 - APAC1CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC05R8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(10).
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-APPROVED-FLAG         PIC X.
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-EXPIRY-DATE           PIC 9(8).
           05  RECC-EXPIRY-DATE-R REDEFINES RECC-EXPIRY-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-PRIORITY              PIC S9(9) COMP.
           05  RECC-CARGO-CLASS           PIC X(4).
           05  RECC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-PERIL-CODE            PIC X(4).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-COUNTRY-CODE          PIC X(2).
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-FILLER          PIC X(36).
