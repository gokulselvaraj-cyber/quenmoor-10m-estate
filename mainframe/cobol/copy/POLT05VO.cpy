      * ==================================================================
      * COPYBOOK : POLT05VO - APAC1TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT05VO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(16).
           05  POLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLT-SURVEYOR-REF          PIC X(12).
           05  POLT-STATUS-CODE           PIC X(3).
           05  POLT-COUNTRY-CODE          PIC X(2).
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-LINE-COUNT            PIC S9(9) COMP.
           05  POLT-UPDATED-TS            PIC X(26).
           05  POLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLT-FILLER          PIC X(28).
