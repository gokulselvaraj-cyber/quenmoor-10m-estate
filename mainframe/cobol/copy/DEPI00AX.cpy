      * ==================================================================
      * COPYBOOK : DEPI00AX - INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI00AX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPI-COUNTRY-CODE          PIC X(2).
           05  DEPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPI-SURVEYOR-REF          PIC X(12).
           05  DEPI-CREATED-BY            PIC X(12).
           05  DEPI-QUANTITY              PIC S9(9) COMP.
           05  DEPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPI-INSURED-NAME          PIC X(60).
           05  DEPI-UPDATED-TS            PIC X(26).
           05  DEPI-LIEN-FLAG             PIC X.
           05  DEPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPI-FILLER          PIC X(25).
