      * ==================================================================
      * COPYBOOK : DEDS04B7 - BALTIC STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS04B7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDS-CONTACT-EMAIL         PIC X(80).
           05  DEDS-SURVEYOR-REF          PIC X(12).
           05  DEDS-TREATY-REF            PIC X(12).
           05  DEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDS-PRIORITY              PIC S9(9) COMP.
           05  DEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDS-CANCELLED-FLAG        PIC X.
           05  DEDS-FILLER          PIC X(35).
