      * ==================================================================
      * COPYBOOK : SHIF04GA - LEVANT FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF04GA.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(16).
           05  SHIF-EXPIRY-DATE           PIC 9(8).
           05  SHIF-EXPIRY-DATE-R REDEFINES SHIF-EXPIRY-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIF-CANCELLED-FLAG        PIC X.
           05  SHIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIF-LINE-COUNT            PIC S9(9) COMP.
           05  SHIF-REMARKS               PIC X(120).
           05  SHIF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIF-UPDATED-TS            PIC X(26).
           05  SHIF-STATUS-CODE           PIC X(3).
           05  SHIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIF-FILLER          PIC X(26).
