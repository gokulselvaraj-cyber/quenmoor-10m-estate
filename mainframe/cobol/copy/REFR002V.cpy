      * ==================================================================
      * COPYBOOK : REFR002V - REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR002V.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(16).
           05  REFR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFR-STATUS-CODE           PIC X(3).
           05  REFR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFR-LIEN-FLAG             PIC X.
           05  REFR-SETTLEMENT-DATE       PIC 9(8).
           05  REFR-SETTLEMENT-DATE-R REDEFINES REFR-SETTLEMENT-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-TREATY-REF            PIC X(12).
           05  REFR-CURRENCY-CODE         PIC X(3).
           05  REFR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFR-LINE-COUNT            PIC S9(9) COMP.
           05  REFR-EXPIRY-DATE           PIC 9(8).
           05  REFR-EXPIRY-DATE-R REDEFINES REFR-EXPIRY-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-FILLER          PIC X(23).
