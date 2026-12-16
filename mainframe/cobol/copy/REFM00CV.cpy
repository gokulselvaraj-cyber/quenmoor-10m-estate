      * ==================================================================
      * COPYBOOK : REFM00CV - MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM00CV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(10).
           05  REFM-TREATY-REF            PIC X(12).
           05  REFM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFM-LIEN-FLAG             PIC X.
           05  REFM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFM-SETTLEMENT-DATE       PIC 9(8).
           05  REFM-SETTLEMENT-DATE-R REDEFINES REFM-SETTLEMENT-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-STATUS-CODE           PIC X(3).
           05  REFM-EXPIRY-DATE           PIC 9(8).
           05  REFM-EXPIRY-DATE-R REDEFINES REFM-EXPIRY-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-FILLER          PIC X(23).
