      * ==================================================================
      * COPYBOOK : VOYH0660 - AMER1HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH0660.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(10).
           05  VOYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYH-UPDATED-TS            PIC X(26).
           05  VOYH-COUNTRY-CODE          PIC X(2).
           05  VOYH-QUANTITY              PIC S9(9) COMP.
           05  VOYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYH-TREATY-REF            PIC X(12).
           05  VOYH-VESSEL-NAME           PIC X(40).
           05  VOYH-FILLER          PIC X(16).
