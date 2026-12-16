      * ==================================================================
      * COPYBOOK : ALLB02RY - NORDIC BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB02RY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-INSURED-NAME          PIC X(60).
           05  ALLB-LIEN-FLAG             PIC X.
           05  ALLB-PERIL-CODE            PIC X(4).
           05  ALLB-CREATED-BY            PIC X(12).
           05  ALLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLB-SURVEYOR-REF          PIC X(12).
           05  ALLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLB-CANCELLED-FLAG        PIC X.
           05  ALLB-CURRENCY-CODE         PIC X(3).
           05  ALLB-CREATED-TS            PIC X(26).
           05  ALLB-FILLER          PIC X(38).
