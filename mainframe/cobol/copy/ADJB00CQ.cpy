      * ==================================================================
      * COPYBOOK : ADJB00CQ - BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB00CQ.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(12).
           05  ADJB-CREATED-TS            PIC X(26).
           05  ADJB-STATUS-CODE           PIC X(3).
           05  ADJB-LIEN-FLAG             PIC X.
           05  ADJB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJB-CANCELLED-FLAG        PIC X.
           05  ADJB-PERIL-CODE            PIC X(4).
           05  ADJB-QUANTITY              PIC S9(9) COMP.
           05  ADJB-SURVEYOR-REF          PIC X(12).
           05  ADJB-FILLER          PIC X(18).
