      * ==================================================================
      * COPYBOOK : INSF0474 - BALTIC FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF0474.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(32).
