      * ==================================================================
      * COPYBOOK : CONB04WC - LEVANT BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB04WC.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(12).
           05  CONB-REMARKS               PIC X(120).
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-EXPIRY-DATE           PIC 9(8).
           05  CONB-EXPIRY-DATE-R REDEFINES CONB-EXPIRY-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-COUNTRY-CODE          PIC X(2).
           05  CONB-TREATY-REF            PIC X(12).
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-UPDATED-TS            PIC X(26).
           05  CONB-SURVEYOR-REF          PIC X(12).
           05  CONB-PORT-OF-LOADING       PIC X(5).
           05  CONB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-LIEN-FLAG             PIC X.
           05  CONB-FILLER          PIC X(28).
