      * ==================================================================
      * COPYBOOK : SURC071S - NORDIC1CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC071S.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(12).
           05  SURC-CONTACT-EMAIL         PIC X(80).
           05  SURC-BROKER-REF            PIC X(14).
           05  SURC-COUNTRY-CODE          PIC X(2).
           05  SURC-REMARKS               PIC X(120).
           05  SURC-QUANTITY              PIC S9(9) COMP.
           05  SURC-TREATY-REF            PIC X(12).
           05  SURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURC-VESSEL-NAME           PIC X(40).
           05  SURC-APPROVED-FLAG         PIC X.
           05  SURC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURC-FILLER          PIC X(32).
