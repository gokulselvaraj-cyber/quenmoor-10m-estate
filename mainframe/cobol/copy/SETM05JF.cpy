      * ==================================================================
      * COPYBOOK : SETM05JF - EMEA1MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM05JF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(12).
           05  SETM-UPDATED-TS            PIC X(26).
           05  SETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETM-COUNTRY-CODE          PIC X(2).
           05  SETM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETM-APPROVED-FLAG         PIC X.
           05  SETM-CONTACT-EMAIL         PIC X(80).
           05  SETM-PERIL-CODE            PIC X(4).
           05  SETM-TREATY-REF            PIC X(12).
           05  SETM-INSURED-NAME          PIC X(60).
           05  SETM-FILLER          PIC X(19).
