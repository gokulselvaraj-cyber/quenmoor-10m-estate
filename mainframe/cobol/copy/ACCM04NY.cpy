      * ==================================================================
      * COPYBOOK : ACCM04NY - LEVANT MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM04NY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(16).
           05  ACCM-EXPIRY-DATE           PIC 9(8).
           05  ACCM-EXPIRY-DATE-R REDEFINES ACCM-EXPIRY-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-PORT-OF-LOADING       PIC X(5).
           05  ACCM-CANCELLED-FLAG        PIC X.
           05  ACCM-VOYAGE-REF            PIC X(16).
           05  ACCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-QUANTITY              PIC S9(9) COMP.
           05  ACCM-CREATED-BY            PIC X(12).
           05  ACCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCM-STATUS-CODE           PIC X(3).
           05  ACCM-CURRENCY-CODE         PIC X(3).
           05  ACCM-PRIORITY              PIC S9(9) COMP.
           05  ACCM-CREATED-TS            PIC X(26).
           05  ACCM-FILLER          PIC X(38).
