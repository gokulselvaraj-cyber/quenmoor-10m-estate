      * ==================================================================
      * COPYBOOK : INSF04R4 - LEVANT FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF04R4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-CONTACT-EMAIL         PIC X(80).
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-CANCELLED-FLAG        PIC X.
           05  INSF-FILLER          PIC X(32).
