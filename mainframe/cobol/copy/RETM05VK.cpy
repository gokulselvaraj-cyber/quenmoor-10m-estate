      * ==================================================================
      * COPYBOOK : RETM05VK - APAC1MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM05VK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(16).
           05  RETM-APPROVED-FLAG         PIC X.
           05  RETM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETM-PRIORITY              PIC S9(9) COMP.
           05  RETM-QUANTITY              PIC S9(9) COMP.
           05  RETM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-CURRENCY-CODE         PIC X(3).
           05  RETM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-REMARKS               PIC X(120).
           05  RETM-FILLER          PIC X(24).
