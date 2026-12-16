      * ==================================================================
      * COPYBOOK : SHIF06OA - NORDIC1FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF06OA.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(16).
           05  SHIF-PORT-OF-LOADING       PIC X(5).
           05  SHIF-STATUS-CODE           PIC X(3).
           05  SHIF-LINE-COUNT            PIC S9(9) COMP.
           05  SHIF-REMARKS               PIC X(120).
           05  SHIF-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIF-UPDATED-TS            PIC X(26).
           05  SHIF-CURRENCY-CODE         PIC X(3).
           05  SHIF-CONTACT-EMAIL         PIC X(80).
           05  SHIF-QUANTITY              PIC S9(9) COMP.
           05  SHIF-SETTLEMENT-DATE       PIC 9(8).
           05  SHIF-SETTLEMENT-DATE-R REDEFINES SHIF-SETTLEMENT-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-VOYAGE-REF            PIC X(16).
           05  SHIF-FILLER          PIC X(26).
