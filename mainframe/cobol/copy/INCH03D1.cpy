      * ==================================================================
      * COPYBOOK : INCH03D1 - GULF HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH03D1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(16).
           05  INCH-CREATED-BY            PIC X(12).
           05  INCH-CANCELLED-FLAG        PIC X.
           05  INCH-SURVEYOR-REF          PIC X(12).
           05  INCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCH-PORT-OF-DISCHARGE     PIC X(5).
           05  INCH-COUNTRY-CODE          PIC X(2).
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-SETTLEMENT-DATE       PIC 9(8).
           05  INCH-SETTLEMENT-DATE-R REDEFINES INCH-SETTLEMENT-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-BROKER-REF            PIC X(14).
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-LIEN-FLAG             PIC X.
           05  INCH-FILLER          PIC X(29).
