      * ==================================================================
      * COPYBOOK : VOYF06L0 - AMER1FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF06L0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(16).
           05  VOYF-PRIORITY              PIC S9(9) COMP.
           05  VOYF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYF-PERIL-CODE            PIC X(4).
           05  VOYF-TREATY-REF            PIC X(12).
           05  VOYF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYF-CURRENCY-CODE         PIC X(3).
           05  VOYF-PORT-OF-LOADING       PIC X(5).
           05  VOYF-COUNTRY-CODE          PIC X(2).
           05  VOYF-FILLER          PIC X(28).
