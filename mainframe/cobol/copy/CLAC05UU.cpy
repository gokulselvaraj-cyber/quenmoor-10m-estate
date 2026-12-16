      * ==================================================================
      * COPYBOOK : CLAC05UU - APAC1CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC05UU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-QUANTITY              PIC S9(9) COMP.
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-FILLER          PIC X(22).
