      * ==================================================================
      * COPYBOOK : REFB02CJ - NORDIC BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB02CJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(10).
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFB-COUNTRY-CODE          PIC X(2).
           05  REFB-QUANTITY              PIC S9(9) COMP.
           05  REFB-STATUS-CODE           PIC X(3).
           05  REFB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFB-CREATED-TS            PIC X(26).
           05  REFB-PORT-OF-LOADING       PIC X(5).
           05  REFB-APPROVED-FLAG         PIC X.
           05  REFB-FILLER          PIC X(35).
