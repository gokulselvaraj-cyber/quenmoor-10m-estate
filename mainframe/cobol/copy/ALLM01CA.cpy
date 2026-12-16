      * ==================================================================
      * COPYBOOK : ALLM01CA - APAC MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM01CA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(10).
           05  ALLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLM-CONTACT-EMAIL         PIC X(80).
           05  ALLM-VESSEL-NAME           PIC X(40).
           05  ALLM-LINE-COUNT            PIC S9(9) COMP.
           05  ALLM-CANCELLED-FLAG        PIC X.
           05  ALLM-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLM-CURRENCY-CODE         PIC X(3).
           05  ALLM-STATUS-CODE           PIC X(3).
           05  ALLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLM-BROKER-REF            PIC X(14).
           05  ALLM-CREATED-TS            PIC X(26).
           05  ALLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLM-FILLER          PIC X(26).
