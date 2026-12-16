      * ==================================================================
      * COPYBOOK : RESB003V - BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB003V.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(10).
           05  RESB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESB-VOYAGE-REF            PIC X(16).
           05  RESB-PERIL-CODE            PIC X(4).
           05  RESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESB-TREATY-REF            PIC X(12).
           05  RESB-CANCELLED-FLAG        PIC X.
           05  RESB-SETTLEMENT-DATE       PIC 9(8).
           05  RESB-SETTLEMENT-DATE-R REDEFINES RESB-SETTLEMENT-DATE.
               10  RESB-YYYY  PIC 9(4).
               10  RESB-MM    PIC 99.
               10  RESB-DD    PIC 99.
           05  RESB-QUANTITY              PIC S9(9) COMP.
           05  RESB-CONTACT-EMAIL         PIC X(80).
           05  RESB-VESSEL-NAME           PIC X(40).
           05  RESB-FILLER          PIC X(35).
