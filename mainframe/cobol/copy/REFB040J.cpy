      * ==================================================================
      * COPYBOOK : REFB040J - BALTIC BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB040J.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(16).
           05  REFB-STATUS-CODE           PIC X(3).
           05  REFB-CREATED-TS            PIC X(26).
           05  REFB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFB-QUANTITY              PIC S9(9) COMP.
           05  REFB-LIEN-FLAG             PIC X.
           05  REFB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFB-APPROVED-FLAG         PIC X.
           05  REFB-SETTLEMENT-DATE       PIC 9(8).
           05  REFB-SETTLEMENT-DATE-R REDEFINES REFB-SETTLEMENT-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-CREATED-BY            PIC X(12).
           05  REFB-FILLER          PIC X(35).
