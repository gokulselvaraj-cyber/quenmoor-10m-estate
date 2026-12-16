      * ==================================================================
      * COPYBOOK : EXCM03F1 - GULF MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM03F1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-FILLER          PIC X(29).
