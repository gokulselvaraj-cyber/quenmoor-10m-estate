      * ==================================================================
      * COPYBOOK : POLB0230 - AMER BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB0230.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLB-PERIL-CODE            PIC X(4).
           05  POLB-EXPIRY-DATE           PIC 9(8).
           05  POLB-EXPIRY-DATE-R REDEFINES POLB-EXPIRY-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-PRIORITY              PIC S9(9) COMP.
           05  POLB-SURVEYOR-REF          PIC X(12).
           05  POLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLB-EFFECTIVE-DATE        PIC 9(8).
           05  POLB-EFFECTIVE-DATE-R REDEFINES POLB-EFFECTIVE-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-CREATED-BY            PIC X(12).
           05  POLB-VESSEL-NAME           PIC X(40).
           05  POLB-FILLER          PIC X(28).
