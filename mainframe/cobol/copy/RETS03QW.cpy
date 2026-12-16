      * ==================================================================
      * COPYBOOK : RETS03QW - GULF STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS03QW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(16).
           05  RETS-INSURED-NAME          PIC X(60).
           05  RETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETS-APPROVED-FLAG         PIC X.
           05  RETS-CURRENCY-CODE         PIC X(3).
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETS-CREATED-BY            PIC X(12).
           05  RETS-CONTACT-EMAIL         PIC X(80).
           05  RETS-FILLER          PIC X(24).
