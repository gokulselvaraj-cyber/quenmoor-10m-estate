      * ==================================================================
      * COPYBOOK : JOUB02KE - NORDIC BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB02KE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(12).
           05  JOUB-CREATED-BY            PIC X(12).
           05  JOUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUB-PRIORITY              PIC S9(9) COMP.
           05  JOUB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUB-UPDATED-TS            PIC X(26).
           05  JOUB-INSURED-NAME          PIC X(60).
           05  JOUB-CANCELLED-FLAG        PIC X.
           05  JOUB-VESSEL-NAME           PIC X(40).
           05  JOUB-FILLER          PIC X(30).
