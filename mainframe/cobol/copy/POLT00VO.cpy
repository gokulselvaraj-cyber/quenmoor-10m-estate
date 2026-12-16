      * ==================================================================
      * COPYBOOK : POLT00VO - EMEA TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT00VO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-BROKER-REF            PIC X(14).
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-LINE-COUNT            PIC S9(9) COMP.
           05  POLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-EFFECTIVE-DATE        PIC 9(8).
           05  POLT-EFFECTIVE-DATE-R REDEFINES POLT-EFFECTIVE-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-VOYAGE-REF            PIC X(16).
           05  POLT-REMARKS               PIC X(120).
           05  POLT-STATUS-CODE           PIC X(3).
           05  POLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-FILLER          PIC X(28).
