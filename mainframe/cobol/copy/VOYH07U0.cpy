      * ==================================================================
      * COPYBOOK : VOYH07U0 - GULF1HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH07U0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(12).
           05  VOYH-SURVEYOR-REF          PIC X(12).
           05  VOYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYH-COUNTRY-CODE          PIC X(2).
           05  VOYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYH-CREATED-TS            PIC X(26).
           05  VOYH-UPDATED-TS            PIC X(26).
           05  VOYH-APPROVED-FLAG         PIC X.
           05  VOYH-PERIL-CODE            PIC X(4).
           05  VOYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYH-CREATED-BY            PIC X(12).
           05  VOYH-FILLER          PIC X(16).
