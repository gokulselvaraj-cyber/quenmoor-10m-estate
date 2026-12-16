      * ==================================================================
      * COPYBOOK : ADJH02RE - NORDIC HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH02RE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(16).
           05  ADJH-PRIORITY              PIC S9(9) COMP.
           05  ADJH-UPDATED-TS            PIC X(26).
           05  ADJH-TREATY-REF            PIC X(12).
           05  ADJH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJH-VESSEL-NAME           PIC X(40).
           05  ADJH-LINE-COUNT            PIC S9(9) COMP.
           05  ADJH-FILLER          PIC X(18).
