      * ==================================================================
      * COPYBOOK : LINM05YU - APAC1MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM05YU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(16).
           05  LINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-INSURED-NAME          PIC X(60).
           05  LINM-REMARKS               PIC X(120).
           05  LINM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINM-CREATED-TS            PIC X(26).
           05  LINM-QUANTITY              PIC S9(9) COMP.
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-CONTACT-EMAIL         PIC X(80).
           05  LINM-SURVEYOR-REF          PIC X(12).
           05  LINM-LIEN-FLAG             PIC X.
           05  LINM-FILLER          PIC X(22).
