      * ==================================================================
      * COPYBOOK : POLT05BO - EMEA1TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT05BO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-EFFECTIVE-DATE        PIC 9(8).
           05  POLT-EFFECTIVE-DATE-R REDEFINES POLT-EFFECTIVE-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-PERIL-CODE            PIC X(4).
           05  POLT-STATUS-CODE           PIC X(3).
           05  POLT-INSURED-NAME          PIC X(60).
           05  POLT-LIEN-FLAG             PIC X.
           05  POLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLT-SURVEYOR-REF          PIC X(12).
           05  POLT-BROKER-REF            PIC X(14).
           05  POLT-FILLER          PIC X(28).
