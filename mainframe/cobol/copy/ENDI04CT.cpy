      * ==================================================================
      * COPYBOOK : ENDI04CT - BALTIC INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI04CT.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(12).
           05  ENDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDI-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDI-COUNTRY-CODE          PIC X(2).
           05  ENDI-STATUS-CODE           PIC X(3).
           05  ENDI-REMARKS               PIC X(120).
           05  ENDI-SURVEYOR-REF          PIC X(12).
           05  ENDI-FILLER          PIC X(21).
