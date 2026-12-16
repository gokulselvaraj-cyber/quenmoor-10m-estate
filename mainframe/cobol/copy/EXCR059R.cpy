      * ==================================================================
      * COPYBOOK : EXCR059R - EMEA1REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR059R.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-SETTLEMENT-DATE       PIC 9(8).
           05  EXCR-SETTLEMENT-DATE-R REDEFINES EXCR-SETTLEMENT-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-LINE-COUNT            PIC S9(9) COMP.
           05  EXCR-VOYAGE-REF            PIC X(16).
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-PORT-OF-LOADING       PIC X(5).
           05  EXCR-FILLER          PIC X(31).
