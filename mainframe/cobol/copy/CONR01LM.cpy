      * ==================================================================
      * COPYBOOK : CONR01LM - APAC REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR01LM.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(12).
           05  CONR-TREATY-REF            PIC X(12).
           05  CONR-PRIORITY              PIC S9(9) COMP.
           05  CONR-VOYAGE-REF            PIC X(16).
           05  CONR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONR-EXPIRY-DATE           PIC 9(8).
           05  CONR-EXPIRY-DATE-R REDEFINES CONR-EXPIRY-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-STATUS-CODE           PIC X(3).
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-FILLER          PIC X(26).
