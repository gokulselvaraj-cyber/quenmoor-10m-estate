      * ==================================================================
      * COPYBOOK : POLT00BO - TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT00BO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(10).
           05  POLT-SURVEYOR-REF          PIC X(12).
           05  POLT-COUNTRY-CODE          PIC X(2).
           05  POLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-CREATED-BY            PIC X(12).
           05  POLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-VOYAGE-REF            PIC X(16).
           05  POLT-STATUS-CODE           PIC X(3).
           05  POLT-FILLER          PIC X(28).
