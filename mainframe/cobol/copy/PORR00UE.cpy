      * ==================================================================
      * COPYBOOK : PORR00UE - EMEA REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR00UE.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(12).
           05  PORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORR-BROKER-REF            PIC X(14).
           05  PORR-PORT-OF-LOADING       PIC X(5).
           05  PORR-PRIORITY              PIC S9(9) COMP.
           05  PORR-QUANTITY              PIC S9(9) COMP.
           05  PORR-APPROVED-FLAG         PIC X.
           05  PORR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-FILLER          PIC X(30).
