      * ==================================================================
      * COPYBOOK : INCM03YP - BALTIC MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM03YP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(16).
           05  INCM-TREATY-REF            PIC X(12).
           05  INCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCM-COUNTRY-CODE          PIC X(2).
           05  INCM-INSURED-NAME          PIC X(60).
           05  INCM-LIEN-FLAG             PIC X.
           05  INCM-PERIL-CODE            PIC X(4).
           05  INCM-SETTLEMENT-DATE       PIC 9(8).
           05  INCM-SETTLEMENT-DATE-R REDEFINES INCM-SETTLEMENT-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-LINE-COUNT            PIC S9(9) COMP.
           05  INCM-PRIORITY              PIC S9(9) COMP.
           05  INCM-FILLER          PIC X(17).
