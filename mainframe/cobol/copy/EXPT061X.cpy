      * ==================================================================
      * COPYBOOK : EXPT061X - APAC1TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT061X.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(16).
           05  EXPT-SURVEYOR-REF          PIC X(12).
           05  EXPT-CREATED-BY            PIC X(12).
           05  EXPT-CURRENCY-CODE         PIC X(3).
           05  EXPT-VOYAGE-REF            PIC X(16).
           05  EXPT-INSURED-NAME          PIC X(60).
           05  EXPT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPT-BROKER-REF            PIC X(14).
           05  EXPT-CONTACT-EMAIL         PIC X(80).
           05  EXPT-FILLER          PIC X(37).
