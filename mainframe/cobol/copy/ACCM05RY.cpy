      * ==================================================================
      * COPYBOOK : ACCM05RY - APAC1MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM05RY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(10).
           05  ACCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-CONTACT-EMAIL         PIC X(80).
           05  ACCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCM-SURVEYOR-REF          PIC X(12).
           05  ACCM-BROKER-REF            PIC X(14).
           05  ACCM-QUANTITY              PIC S9(9) COMP.
           05  ACCM-UPDATED-TS            PIC X(26).
           05  ACCM-PRIORITY              PIC S9(9) COMP.
           05  ACCM-LIEN-FLAG             PIC X.
           05  ACCM-FILLER          PIC X(38).
