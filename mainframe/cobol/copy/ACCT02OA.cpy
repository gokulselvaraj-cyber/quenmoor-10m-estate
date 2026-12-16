      * ==================================================================
      * COPYBOOK : ACCT02OA - NORDIC TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT02OA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-STATUS-CODE           PIC X(3).
           05  ACCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCT-LIEN-FLAG             PIC X.
           05  ACCT-INSURED-NAME          PIC X(60).
           05  ACCT-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCT-PORT-OF-LOADING       PIC X(5).
           05  ACCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-FILLER          PIC X(26).
