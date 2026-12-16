      * ==================================================================
      * COPYBOOK : RETM033K - IBERIA MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM033K.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-QUANTITY              PIC S9(9) COMP.
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-LINE-COUNT            PIC S9(9) COMP.
           05  RETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETM-SURVEYOR-REF          PIC X(12).
           05  RETM-PORT-OF-LOADING       PIC X(5).
           05  RETM-CURRENCY-CODE         PIC X(3).
           05  RETM-EXPIRY-DATE           PIC 9(8).
           05  RETM-EXPIRY-DATE-R REDEFINES RETM-EXPIRY-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-BROKER-REF            PIC X(14).
           05  RETM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-STATUS-CODE           PIC X(3).
           05  RETM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETM-FILLER          PIC X(24).
