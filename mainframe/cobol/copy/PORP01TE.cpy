      * ==================================================================
      * COPYBOOK : PORP01TE - AMER PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP01TE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(12).
           05  PORP-LIEN-FLAG             PIC X.
           05  PORP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORP-TREATY-REF            PIC X(12).
           05  PORP-CANCELLED-FLAG        PIC X.
           05  PORP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORP-QUANTITY              PIC S9(9) COMP.
           05  PORP-PERIL-CODE            PIC X(4).
           05  PORP-APPROVED-FLAG         PIC X.
           05  PORP-UPDATED-TS            PIC X(26).
           05  PORP-VESSEL-NAME           PIC X(40).
           05  PORP-SURVEYOR-REF          PIC X(12).
           05  PORP-FILLER          PIC X(18).
