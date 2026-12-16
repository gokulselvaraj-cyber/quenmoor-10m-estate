      * ==================================================================
      * COPYBOOK : CANR040I - BALTIC REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR040I.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(12).
           05  CANR-VOYAGE-REF            PIC X(16).
           05  CANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANR-CONTACT-EMAIL         PIC X(80).
           05  CANR-SURVEYOR-REF          PIC X(12).
           05  CANR-PORT-OF-DISCHARGE     PIC X(5).
           05  CANR-EFFECTIVE-DATE        PIC 9(8).
           05  CANR-EFFECTIVE-DATE-R REDEFINES CANR-EFFECTIVE-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-CANCELLED-FLAG        PIC X.
           05  CANR-REMARKS               PIC X(120).
           05  CANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANR-FILLER          PIC X(34).
