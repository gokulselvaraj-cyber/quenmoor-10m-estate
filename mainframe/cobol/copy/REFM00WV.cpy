      * ==================================================================
      * COPYBOOK : REFM00WV - EMEA MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM00WV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(10).
           05  REFM-QUANTITY              PIC S9(9) COMP.
           05  REFM-BROKER-REF            PIC X(14).
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFM-REMARKS               PIC X(120).
           05  REFM-INSURED-NAME          PIC X(60).
           05  REFM-CANCELLED-FLAG        PIC X.
           05  REFM-COUNTRY-CODE          PIC X(2).
           05  REFM-FILLER          PIC X(23).
