      * ==================================================================
      * COPYBOOK : ENDM01J5 - APAC MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM01J5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(12).
           05  ENDM-PORT-OF-LOADING       PIC X(5).
           05  ENDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDM-VESSEL-NAME           PIC X(40).
           05  ENDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-CURRENCY-CODE         PIC X(3).
           05  ENDM-CONTACT-EMAIL         PIC X(80).
           05  ENDM-COUNTRY-CODE          PIC X(2).
           05  ENDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDM-PERIL-CODE            PIC X(4).
           05  ENDM-FILLER          PIC X(33).
