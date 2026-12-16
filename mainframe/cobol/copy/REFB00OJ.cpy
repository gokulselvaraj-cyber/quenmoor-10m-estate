      * ==================================================================
      * COPYBOOK : REFB00OJ - EMEA BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB00OJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(10).
           05  REFB-VOYAGE-REF            PIC X(16).
           05  REFB-TREATY-REF            PIC X(12).
           05  REFB-LIEN-FLAG             PIC X.
           05  REFB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFB-CREATED-TS            PIC X(26).
           05  REFB-APPROVED-FLAG         PIC X.
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-CANCELLED-FLAG        PIC X.
           05  REFB-PERIL-CODE            PIC X(4).
           05  REFB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFB-FILLER          PIC X(35).
