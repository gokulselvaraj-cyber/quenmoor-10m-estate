      * ==================================================================
      * COPYBOOK : INSB04EY - BALTIC BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB04EY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-REMARKS               PIC X(120).
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-EFFECTIVE-DATE        PIC 9(8).
           05  INSB-EFFECTIVE-DATE-R REDEFINES INSB-EFFECTIVE-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-FILLER          PIC X(26).
