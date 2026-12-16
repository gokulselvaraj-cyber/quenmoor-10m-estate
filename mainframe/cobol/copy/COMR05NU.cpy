      * ==================================================================
      * COPYBOOK : COMR05NU - APAC1REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR05NU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(12).
           05  COMR-BROKER-REF            PIC X(14).
           05  COMR-SURVEYOR-REF          PIC X(12).
           05  COMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMR-CREATED-BY            PIC X(12).
           05  COMR-PORT-OF-LOADING       PIC X(5).
           05  COMR-UPDATED-TS            PIC X(26).
           05  COMR-COUNTRY-CODE          PIC X(2).
           05  COMR-VESSEL-NAME           PIC X(40).
           05  COMR-CANCELLED-FLAG        PIC X.
           05  COMR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMR-INSURED-NAME          PIC X(60).
           05  COMR-REMARKS               PIC X(120).
           05  COMR-FILLER          PIC X(34).
