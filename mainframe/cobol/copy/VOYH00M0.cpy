      * ==================================================================
      * COPYBOOK : VOYH00M0 - EMEA HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH00M0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(12).
           05  VOYH-VOYAGE-REF            PIC X(16).
           05  VOYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYH-APPROVED-FLAG         PIC X.
           05  VOYH-TREATY-REF            PIC X(12).
           05  VOYH-PRIORITY              PIC S9(9) COMP.
           05  VOYH-FILLER          PIC X(16).
