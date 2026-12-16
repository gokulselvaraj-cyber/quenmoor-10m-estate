      * ==================================================================
      * COPYBOOK : COVP02QI - NORDIC PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP02QI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(10).
           05  COVP-CURRENCY-CODE         PIC X(3).
           05  COVP-LIEN-FLAG             PIC X.
           05  COVP-PRIORITY              PIC S9(9) COMP.
           05  COVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-TREATY-REF            PIC X(12).
           05  COVP-CONTACT-EMAIL         PIC X(80).
           05  COVP-REMARKS               PIC X(120).
           05  COVP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVP-FILLER          PIC X(34).
