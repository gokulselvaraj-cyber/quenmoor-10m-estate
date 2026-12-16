      * ==================================================================
      * COPYBOOK : INST00Q4 - EMEA TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST00Q4.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-VOYAGE-REF            PIC X(16).
           05  INST-CREATED-BY            PIC X(12).
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-BROKER-REF            PIC X(14).
           05  INST-REMARKS               PIC X(120).
           05  INST-FILLER          PIC X(20).
