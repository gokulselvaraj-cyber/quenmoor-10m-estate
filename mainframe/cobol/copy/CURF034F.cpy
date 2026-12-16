      * ==================================================================
      * COPYBOOK : CURF034F - IBERIA FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF034F.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(10).
           05  CURF-COUNTRY-CODE          PIC X(2).
           05  CURF-PORT-OF-DISCHARGE     PIC X(5).
           05  CURF-LIEN-FLAG             PIC X.
           05  CURF-CONTACT-EMAIL         PIC X(80).
           05  CURF-TREATY-REF            PIC X(12).
           05  CURF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-INSURED-NAME          PIC X(60).
           05  CURF-SURVEYOR-REF          PIC X(12).
           05  CURF-UPDATED-TS            PIC X(26).
           05  CURF-BROKER-REF            PIC X(14).
           05  CURF-APPROVED-FLAG         PIC X.
           05  CURF-FILLER          PIC X(31).
