      * ==================================================================
      * COPYBOOK : RECB07A8 - IBERIA1BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB07A8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-PERIL-CODE            PIC X(4).
           05  RECB-INSURED-NAME          PIC X(60).
           05  RECB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-EFFECTIVE-DATE        PIC 9(8).
           05  RECB-EFFECTIVE-DATE-R REDEFINES RECB-EFFECTIVE-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-PORT-OF-LOADING       PIC X(5).
           05  RECB-APPROVED-FLAG         PIC X.
           05  RECB-FILLER          PIC X(24).
