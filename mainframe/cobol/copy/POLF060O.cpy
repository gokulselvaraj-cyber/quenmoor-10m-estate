      * ==================================================================
      * COPYBOOK : POLF060O - APAC1FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF060O.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(12).
           05  POLF-CANCELLED-FLAG        PIC X.
           05  POLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLF-CREATED-TS            PIC X(26).
           05  POLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLF-CONTACT-EMAIL         PIC X(80).
           05  POLF-UPDATED-TS            PIC X(26).
           05  POLF-FILLER          PIC X(16).
