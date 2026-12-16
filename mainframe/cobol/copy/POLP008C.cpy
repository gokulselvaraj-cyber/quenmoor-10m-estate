      * ==================================================================
      * COPYBOOK : POLP008C - PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP008C.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(10).
           05  POLP-EFFECTIVE-DATE        PIC 9(8).
           05  POLP-EFFECTIVE-DATE-R REDEFINES POLP-EFFECTIVE-DATE.
               10  POLP-YYYY  PIC 9(4).
               10  POLP-MM    PIC 99.
               10  POLP-DD    PIC 99.
           05  POLP-INSURED-NAME          PIC X(60).
           05  POLP-PORT-OF-LOADING       PIC X(5).
           05  POLP-QUANTITY              PIC S9(9) COMP.
           05  POLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLP-LIEN-FLAG             PIC X.
           05  POLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLP-SURVEYOR-REF          PIC X(12).
           05  POLP-VESSEL-NAME           PIC X(40).
           05  POLP-FILLER          PIC X(28).
