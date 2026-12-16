      * ==================================================================
      * COPYBOOK : ALLM008A - MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM008A.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(16).
           05  ALLM-STATUS-CODE           PIC X(3).
           05  ALLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLM-CANCELLED-FLAG        PIC X.
           05  ALLM-SURVEYOR-REF          PIC X(12).
           05  ALLM-SETTLEMENT-DATE       PIC 9(8).
           05  ALLM-SETTLEMENT-DATE-R REDEFINES ALLM-SETTLEMENT-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-PRIORITY              PIC S9(9) COMP.
           05  ALLM-QUANTITY              PIC S9(9) COMP.
           05  ALLM-VESSEL-NAME           PIC X(40).
           05  ALLM-CONTACT-EMAIL         PIC X(80).
           05  ALLM-FILLER          PIC X(26).
