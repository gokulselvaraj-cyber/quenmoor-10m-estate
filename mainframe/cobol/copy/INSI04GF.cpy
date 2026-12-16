      * ==================================================================
      * COPYBOOK : INSI04GF - LEVANT INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI04GF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-FILLER          PIC X(31).
