      * ==================================================================
      * COPYBOOK : CARR04GW - LEVANT REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR04GW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(12).
           05  CARR-CONTACT-EMAIL         PIC X(80).
           05  CARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARR-CURRENCY-CODE         PIC X(3).
           05  CARR-BROKER-REF            PIC X(14).
           05  CARR-VESSEL-NAME           PIC X(40).
           05  CARR-CANCELLED-FLAG        PIC X.
           05  CARR-SURVEYOR-REF          PIC X(12).
           05  CARR-INSURED-NAME          PIC X(60).
           05  CARR-FILLER          PIC X(24).
