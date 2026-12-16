      * ==================================================================
      * COPYBOOK : RECI05C8 - EMEA1INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI05C8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(10).
           05  RECI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECI-BROKER-REF            PIC X(14).
           05  RECI-APPROVED-FLAG         PIC X.
           05  RECI-QUANTITY              PIC S9(9) COMP.
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECI-LINE-COUNT            PIC S9(9) COMP.
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-FILLER          PIC X(24).
