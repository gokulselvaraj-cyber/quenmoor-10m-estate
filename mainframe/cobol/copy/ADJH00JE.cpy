      * ==================================================================
      * COPYBOOK : ADJH00JE - HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH00JE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(16).
           05  ADJH-PERIL-CODE            PIC X(4).
           05  ADJH-TREATY-REF            PIC X(12).
           05  ADJH-CREATED-BY            PIC X(12).
           05  ADJH-BROKER-REF            PIC X(14).
           05  ADJH-PRIORITY              PIC S9(9) COMP.
           05  ADJH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJH-QUANTITY              PIC S9(9) COMP.
           05  ADJH-FILLER          PIC X(18).
