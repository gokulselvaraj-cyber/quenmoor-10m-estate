      * ==================================================================
      * COPYBOOK : ENDT01RH - AMER TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT01RH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(10).
           05  ENDT-APPROVED-FLAG         PIC X.
           05  ENDT-CURRENCY-CODE         PIC X(3).
           05  ENDT-LINE-COUNT            PIC S9(9) COMP.
           05  ENDT-PORT-OF-LOADING       PIC X(5).
           05  ENDT-TREATY-REF            PIC X(12).
           05  ENDT-CANCELLED-FLAG        PIC X.
           05  ENDT-CREATED-TS            PIC X(26).
           05  ENDT-INSURED-NAME          PIC X(60).
           05  ENDT-FILLER          PIC X(21).
