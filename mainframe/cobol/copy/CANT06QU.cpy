      * ==================================================================
      * COPYBOOK : CANT06QU - NORDIC1TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT06QU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-TREATY-REF            PIC X(12).
           05  CANT-CURRENCY-CODE         PIC X(3).
           05  CANT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANT-COUNTRY-CODE          PIC X(2).
           05  CANT-LINE-COUNT            PIC S9(9) COMP.
           05  CANT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANT-VESSEL-NAME           PIC X(40).
           05  CANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANT-VOYAGE-REF            PIC X(16).
           05  CANT-FILLER          PIC X(22).
