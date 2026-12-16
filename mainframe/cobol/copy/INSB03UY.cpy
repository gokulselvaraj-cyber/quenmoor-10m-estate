      * ==================================================================
      * COPYBOOK : INSB03UY - GULF BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB03UY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-LIEN-FLAG             PIC X.
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-PORT-OF-DISCHARGE     PIC X(5).
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-EFFECTIVE-DATE        PIC 9(8).
           05  INSB-EFFECTIVE-DATE-R REDEFINES INSB-EFFECTIVE-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-FILLER          PIC X(26).
