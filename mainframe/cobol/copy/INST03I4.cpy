      * ==================================================================
      * COPYBOOK : INST03I4 - GULF TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST03I4.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-LIEN-FLAG             PIC X.
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-CREATED-BY            PIC X(12).
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-FILLER          PIC X(20).
