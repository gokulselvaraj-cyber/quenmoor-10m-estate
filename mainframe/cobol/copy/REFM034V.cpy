      * ==================================================================
      * COPYBOOK : REFM034V - IBERIA MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM034V.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(16).
           05  REFM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFM-CONTACT-EMAIL         PIC X(80).
           05  REFM-CARGO-CLASS           PIC X(4).
           05  REFM-STATUS-CODE           PIC X(3).
           05  REFM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFM-SETTLEMENT-DATE       PIC 9(8).
           05  REFM-SETTLEMENT-DATE-R REDEFINES REFM-SETTLEMENT-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-PORT-OF-DISCHARGE     PIC X(5).
           05  REFM-REMARKS               PIC X(120).
           05  REFM-BROKER-REF            PIC X(14).
           05  REFM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-FILLER          PIC X(23).
