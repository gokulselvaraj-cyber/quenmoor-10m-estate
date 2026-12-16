      * ==================================================================
      * COPYBOOK : EXCR081R - GULF1REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR081R.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCR-LINE-COUNT            PIC S9(9) COMP.
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-QUANTITY              PIC S9(9) COMP.
           05  EXCR-FILLER          PIC X(31).
