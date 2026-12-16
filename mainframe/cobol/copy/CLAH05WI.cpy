      * ==================================================================
      * COPYBOOK : CLAH05WI - APAC1HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH05WI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-BROKER-REF            PIC X(14).
           05  CLAH-CARGO-CLASS           PIC X(4).
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-INSURED-NAME          PIC X(60).
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-REMARKS               PIC X(120).
           05  CLAH-FILLER          PIC X(34).
