      * ==================================================================
      * COPYBOOK : TARH0225 - AMER HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH0225.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(12).
           05  TARH-APPROVED-FLAG         PIC X.
           05  TARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARH-PRIORITY              PIC S9(9) COMP.
           05  TARH-SURVEYOR-REF          PIC X(12).
           05  TARH-BROKER-REF            PIC X(14).
           05  TARH-STATUS-CODE           PIC X(3).
           05  TARH-CANCELLED-FLAG        PIC X.
           05  TARH-VESSEL-NAME           PIC X(40).
           05  TARH-FILLER          PIC X(21).
