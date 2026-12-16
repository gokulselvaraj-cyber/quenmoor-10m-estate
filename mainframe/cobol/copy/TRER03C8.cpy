      * ==================================================================
      * COPYBOOK : TRER03C8 - GULF REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER03C8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(16).
           05  TRER-CONTACT-EMAIL         PIC X(80).
           05  TRER-VESSEL-NAME           PIC X(40).
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-BROKER-REF            PIC X(14).
           05  TRER-APPROVED-FLAG         PIC X.
           05  TRER-INSURED-NAME          PIC X(60).
           05  TRER-EFFECTIVE-DATE        PIC 9(8).
           05  TRER-EFFECTIVE-DATE-R REDEFINES TRER-EFFECTIVE-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-PORT-OF-DISCHARGE     PIC X(5).
           05  TRER-SETTLEMENT-DATE       PIC 9(8).
           05  TRER-SETTLEMENT-DATE-R REDEFINES TRER-SETTLEMENT-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-FILLER          PIC X(24).
