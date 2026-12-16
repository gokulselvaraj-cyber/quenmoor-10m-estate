      * ==================================================================
      * COPYBOOK : POLS01AO - APAC STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS01AO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(16).
           05  POLS-PORT-OF-LOADING       PIC X(5).
           05  POLS-PRIORITY              PIC S9(9) COMP.
           05  POLS-VOYAGE-REF            PIC X(16).
           05  POLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLS-BROKER-REF            PIC X(14).
           05  POLS-LINE-COUNT            PIC S9(9) COMP.
           05  POLS-EFFECTIVE-DATE        PIC 9(8).
           05  POLS-EFFECTIVE-DATE-R REDEFINES POLS-EFFECTIVE-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-QUANTITY              PIC S9(9) COMP.
           05  POLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLS-VESSEL-NAME           PIC X(40).
           05  POLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLS-FILLER          PIC X(16).
