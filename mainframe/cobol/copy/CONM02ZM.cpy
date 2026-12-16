      * ==================================================================
      * COPYBOOK : CONM02ZM - IBERIA MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM02ZM.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-SURVEYOR-REF          PIC X(12).
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-PORT-OF-DISCHARGE     PIC X(5).
           05  CONM-TREATY-REF            PIC X(12).
           05  CONM-SETTLEMENT-DATE       PIC 9(8).
           05  CONM-SETTLEMENT-DATE-R REDEFINES CONM-SETTLEMENT-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-PRIORITY              PIC S9(9) COMP.
           05  CONM-CANCELLED-FLAG        PIC X.
           05  CONM-CONTACT-EMAIL         PIC X(80).
           05  CONM-FILLER          PIC X(26).
