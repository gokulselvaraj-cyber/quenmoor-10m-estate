      * ==================================================================
      * COPYBOOK : STAH0449 - BALTIC HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH0449.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAH-VESSEL-NAME           PIC X(40).
           05  STAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAH-BROKER-REF            PIC X(14).
           05  STAH-TREATY-REF            PIC X(12).
           05  STAH-COUNTRY-CODE          PIC X(2).
           05  STAH-UPDATED-TS            PIC X(26).
           05  STAH-INSURED-NAME          PIC X(60).
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-FILLER          PIC X(25).
