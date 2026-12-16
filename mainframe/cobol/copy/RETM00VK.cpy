      * ==================================================================
      * COPYBOOK : RETM00VK - EMEA MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM00VK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(10).
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-SETTLEMENT-DATE       PIC 9(8).
           05  RETM-SETTLEMENT-DATE-R REDEFINES RETM-SETTLEMENT-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-TREATY-REF            PIC X(12).
           05  RETM-CONTACT-EMAIL         PIC X(80).
           05  RETM-CURRENCY-CODE         PIC X(3).
           05  RETM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETM-FILLER          PIC X(24).
