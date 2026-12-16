      * ==================================================================
      * COPYBOOK : ACCO07UY - GULF1OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO07UY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(16).
           05  ACCO-VESSEL-NAME           PIC X(40).
           05  ACCO-BROKER-REF            PIC X(14).
           05  ACCO-STATUS-CODE           PIC X(3).
           05  ACCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCO-CONTACT-EMAIL         PIC X(80).
           05  ACCO-CREATED-BY            PIC X(12).
           05  ACCO-COUNTRY-CODE          PIC X(2).
           05  ACCO-INSURED-NAME          PIC X(60).
           05  ACCO-CANCELLED-FLAG        PIC X.
           05  ACCO-FILLER          PIC X(26).
