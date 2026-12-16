      * ==================================================================
      * COPYBOOK : SURT02DG - NORDIC TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT02DG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(16).
           05  SURT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURT-APPROVED-FLAG         PIC X.
           05  SURT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURT-LINE-COUNT            PIC S9(9) COMP.
           05  SURT-CREATED-BY            PIC X(12).
           05  SURT-VESSEL-NAME           PIC X(40).
           05  SURT-PORT-OF-LOADING       PIC X(5).
           05  SURT-UPDATED-TS            PIC X(26).
           05  SURT-CREATED-TS            PIC X(26).
           05  SURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURT-BROKER-REF            PIC X(14).
           05  SURT-FILLER          PIC X(20).
