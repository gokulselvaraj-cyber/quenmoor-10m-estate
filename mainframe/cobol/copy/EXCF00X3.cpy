      * ==================================================================
      * COPYBOOK : EXCF00X3 - EMEA FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF00X3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCF-BROKER-REF            PIC X(14).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-QUANTITY              PIC S9(9) COMP.
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-INSURED-NAME          PIC X(60).
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-FILLER          PIC X(31).
