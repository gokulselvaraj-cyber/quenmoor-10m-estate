      * ==================================================================
      * COPYBOOK : INSF05KM - APAC1FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF05KM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-CONTACT-EMAIL         PIC X(80).
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-UPDATED-TS            PIC X(26).
           05  INSF-REMARKS               PIC X(120).
           05  INSF-FILLER          PIC X(38).
