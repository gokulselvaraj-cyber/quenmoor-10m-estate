      * ==================================================================
      * COPYBOOK : CLAH05K1 - APAC1HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH05K1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(10).
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-CARGO-CLASS           PIC X(4).
           05  CLAH-APPROVED-FLAG         PIC X.
           05  CLAH-QUANTITY              PIC S9(9) COMP.
           05  CLAH-CREATED-BY            PIC X(12).
           05  CLAH-INSURED-NAME          PIC X(60).
           05  CLAH-FILLER          PIC X(17).
