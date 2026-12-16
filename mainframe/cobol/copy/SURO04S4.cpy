      * ==================================================================
      * COPYBOOK : SURO04S4 - LEVANT OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO04S4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(16).
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURO-LINE-COUNT            PIC S9(9) COMP.
           05  SURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURO-BROKER-REF            PIC X(14).
           05  SURO-PERIL-CODE            PIC X(4).
           05  SURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURO-FILLER          PIC X(20).
