      * ==================================================================
      * COPYBOOK : TART04K5 - LEVANT TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART04K5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(10).
           05  TART-BROKER-REF            PIC X(14).
           05  TART-COUNTRY-CODE          PIC X(2).
           05  TART-VESSEL-NAME           PIC X(40).
           05  TART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TART-LINE-COUNT            PIC S9(9) COMP.
           05  TART-LIEN-FLAG             PIC X.
           05  TART-PORT-OF-LOADING       PIC X(5).
           05  TART-TREATY-REF            PIC X(12).
           05  TART-SURVEYOR-REF          PIC X(12).
           05  TART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TART-FILLER          PIC X(21).
