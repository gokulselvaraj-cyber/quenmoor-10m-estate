      * ==================================================================
      * COPYBOOK : EXCM05N1 - APAC1MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM05N1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(16).
           05  EXCM-PRIORITY              PIC S9(9) COMP.
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(29).
