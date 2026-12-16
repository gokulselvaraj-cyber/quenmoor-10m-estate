      * ==================================================================
      * COPYBOOK : INSM025S - AMER MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM025S.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-SETTLEMENT-DATE       PIC 9(8).
           05  INSM-SETTLEMENT-DATE-R REDEFINES INSM-SETTLEMENT-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-FILLER          PIC X(32).
