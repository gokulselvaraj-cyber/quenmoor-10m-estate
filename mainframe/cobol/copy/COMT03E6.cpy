      * ==================================================================
      * COPYBOOK : COMT03E6 - GULF TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT03E6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(16).
           05  COMT-COUNTRY-CODE          PIC X(2).
           05  COMT-REMARKS               PIC X(120).
           05  COMT-INSURED-NAME          PIC X(60).
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMT-PORT-OF-DISCHARGE     PIC X(5).
           05  COMT-LINE-COUNT            PIC S9(9) COMP.
           05  COMT-CANCELLED-FLAG        PIC X.
           05  COMT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMT-QUANTITY              PIC S9(9) COMP.
           05  COMT-CREATED-BY            PIC X(12).
           05  COMT-CONTACT-EMAIL         PIC X(80).
           05  COMT-FILLER          PIC X(22).
