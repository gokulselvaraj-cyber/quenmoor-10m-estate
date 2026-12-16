      * ==================================================================
      * COPYBOOK : CANR018I - APAC REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR018I.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(10).
           05  CANR-LIEN-FLAG             PIC X.
           05  CANR-APPROVED-FLAG         PIC X.
           05  CANR-CANCELLED-FLAG        PIC X.
           05  CANR-CURRENCY-CODE         PIC X(3).
           05  CANR-CONTACT-EMAIL         PIC X(80).
           05  CANR-PORT-OF-LOADING       PIC X(5).
           05  CANR-SURVEYOR-REF          PIC X(12).
           05  CANR-PRIORITY              PIC S9(9) COMP.
           05  CANR-LINE-COUNT            PIC S9(9) COMP.
           05  CANR-QUANTITY              PIC S9(9) COMP.
           05  CANR-FILLER          PIC X(34).
