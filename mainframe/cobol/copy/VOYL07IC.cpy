      * ==================================================================
      * COPYBOOK : VOYL07IC - IBERIA1LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL07IC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(12).
           05  VOYL-UPDATED-TS            PIC X(26).
           05  VOYL-SETTLEMENT-DATE       PIC 9(8).
           05  VOYL-SETTLEMENT-DATE-R REDEFINES VOYL-SETTLEMENT-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYL-VESSEL-NAME           PIC X(40).
           05  VOYL-APPROVED-FLAG         PIC X.
           05  VOYL-QUANTITY              PIC S9(9) COMP.
           05  VOYL-SURVEYOR-REF          PIC X(12).
           05  VOYL-PERIL-CODE            PIC X(4).
           05  VOYL-FILLER          PIC X(28).
