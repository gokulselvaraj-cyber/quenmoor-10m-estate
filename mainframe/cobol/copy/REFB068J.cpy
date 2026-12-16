      * ==================================================================
      * COPYBOOK : REFB068J - AMER1BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB068J.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(10).
           05  REFB-CANCELLED-FLAG        PIC X.
           05  REFB-TREATY-REF            PIC X(12).
           05  REFB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-VOYAGE-REF            PIC X(16).
           05  REFB-PORT-OF-LOADING       PIC X(5).
           05  REFB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFB-SETTLEMENT-DATE       PIC 9(8).
           05  REFB-SETTLEMENT-DATE-R REDEFINES REFB-SETTLEMENT-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-STATUS-CODE           PIC X(3).
           05  REFB-QUANTITY              PIC S9(9) COMP.
           05  REFB-EXPIRY-DATE           PIC 9(8).
           05  REFB-EXPIRY-DATE-R REDEFINES REFB-EXPIRY-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-CREATED-BY            PIC X(12).
           05  REFB-FILLER          PIC X(35).
