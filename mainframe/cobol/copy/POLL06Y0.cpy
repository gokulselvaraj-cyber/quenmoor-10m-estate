      * ==================================================================
      * COPYBOOK : POLL06Y0 - NORDIC1LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL06Y0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(10).
           05  POLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLL-VESSEL-NAME           PIC X(40).
           05  POLL-CREATED-BY            PIC X(12).
           05  POLL-PORT-OF-LOADING       PIC X(5).
           05  POLL-PERIL-CODE            PIC X(4).
           05  POLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLL-REMARKS               PIC X(120).
           05  POLL-LIEN-FLAG             PIC X.
           05  POLL-FILLER          PIC X(16).
