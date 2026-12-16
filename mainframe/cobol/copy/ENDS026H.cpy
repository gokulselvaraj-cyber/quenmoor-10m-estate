      * ==================================================================
      * COPYBOOK : ENDS026H - AMER STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS026H.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(12).
           05  ENDS-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDS-PRIORITY              PIC S9(9) COMP.
           05  ENDS-STATUS-CODE           PIC X(3).
           05  ENDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDS-CREATED-TS            PIC X(26).
           05  ENDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-CONTACT-EMAIL         PIC X(80).
           05  ENDS-CURRENCY-CODE         PIC X(3).
           05  ENDS-FILLER          PIC X(33).
