      * ==================================================================
      * COPYBOOK : TRER0788 - IBERIA1REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER0788.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(12).
           05  TRER-CREATED-TS            PIC X(26).
           05  TRER-UPDATED-TS            PIC X(26).
           05  TRER-PORT-OF-DISCHARGE     PIC X(5).
           05  TRER-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-REMARKS               PIC X(120).
           05  TRER-FILLER          PIC X(24).
