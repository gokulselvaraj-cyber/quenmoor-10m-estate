      * ==================================================================
      * COPYBOOK : TREF03FK - GULF FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF03FK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(10).
           05  TREF-REMARKS               PIC X(120).
           05  TREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREF-QUANTITY              PIC S9(9) COMP.
           05  TREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREF-COUNTRY-CODE          PIC X(2).
           05  TREF-PORT-OF-LOADING       PIC X(5).
           05  TREF-CREATED-BY            PIC X(12).
           05  TREF-PERIL-CODE            PIC X(4).
           05  TREF-BROKER-REF            PIC X(14).
           05  TREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-FILLER          PIC X(24).
