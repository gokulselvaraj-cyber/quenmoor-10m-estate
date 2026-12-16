      * ==================================================================
      * COPYBOOK : CANH00CU - HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH00CU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(10).
           05  CANH-CONTACT-EMAIL         PIC X(80).
           05  CANH-SETTLEMENT-DATE       PIC 9(8).
           05  CANH-SETTLEMENT-DATE-R REDEFINES CANH-SETTLEMENT-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-PORT-OF-DISCHARGE     PIC X(5).
           05  CANH-LIEN-FLAG             PIC X.
           05  CANH-SURVEYOR-REF          PIC X(12).
           05  CANH-PRIORITY              PIC S9(9) COMP.
           05  CANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-CREATED-BY            PIC X(12).
           05  CANH-TREATY-REF            PIC X(12).
           05  CANH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANH-APPROVED-FLAG         PIC X.
           05  CANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANH-FILLER          PIC X(22).
