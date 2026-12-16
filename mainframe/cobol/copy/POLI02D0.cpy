      * ==================================================================
      * COPYBOOK : POLI02D0 - NORDIC INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI02D0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-UPDATED-TS            PIC X(26).
           05  POLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLI-PRIORITY              PIC S9(9) COMP.
           05  POLI-BROKER-REF            PIC X(14).
           05  POLI-SURVEYOR-REF          PIC X(12).
           05  POLI-INSURED-NAME          PIC X(60).
           05  POLI-PORT-OF-LOADING       PIC X(5).
           05  POLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLI-FILLER          PIC X(28).
