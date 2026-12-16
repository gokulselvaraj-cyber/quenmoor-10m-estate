      * ==================================================================
      * COPYBOOK : SHIF07SA - GULF1FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF07SA.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(10).
           05  SHIF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIF-EFFECTIVE-DATE        PIC 9(8).
           05  SHIF-EFFECTIVE-DATE-R REDEFINES SHIF-EFFECTIVE-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-APPROVED-FLAG         PIC X.
           05  SHIF-INSURED-NAME          PIC X(60).
           05  SHIF-CONTACT-EMAIL         PIC X(80).
           05  SHIF-CREATED-TS            PIC X(26).
           05  SHIF-CURRENCY-CODE         PIC X(3).
           05  SHIF-FILLER          PIC X(26).
