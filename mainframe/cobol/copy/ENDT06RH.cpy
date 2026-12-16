      * ==================================================================
      * COPYBOOK : ENDT06RH - NORDIC1TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT06RH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(12).
           05  ENDT-PRIORITY              PIC S9(9) COMP.
           05  ENDT-CURRENCY-CODE         PIC X(3).
           05  ENDT-CREATED-TS            PIC X(26).
           05  ENDT-COUNTRY-CODE          PIC X(2).
           05  ENDT-SURVEYOR-REF          PIC X(12).
           05  ENDT-INSURED-NAME          PIC X(60).
           05  ENDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDT-STATUS-CODE           PIC X(3).
           05  ENDT-FILLER          PIC X(21).
