      * ==================================================================
      * COPYBOOK : PAYB01WG - AMER BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB01WG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(16).
           05  PAYB-APPROVED-FLAG         PIC X.
           05  PAYB-PORT-OF-LOADING       PIC X(5).
           05  PAYB-STATUS-CODE           PIC X(3).
           05  PAYB-VOYAGE-REF            PIC X(16).
           05  PAYB-CREATED-TS            PIC X(26).
           05  PAYB-QUANTITY              PIC S9(9) COMP.
           05  PAYB-EFFECTIVE-DATE        PIC 9(8).
           05  PAYB-EFFECTIVE-DATE-R REDEFINES PAYB-EFFECTIVE-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-CANCELLED-FLAG        PIC X.
           05  PAYB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-FILLER          PIC X(32).
