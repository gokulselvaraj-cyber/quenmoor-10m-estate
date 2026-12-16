      * ==================================================================
      * COPYBOOK : CONP07KM - IBERIA1PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP07KM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(16).
           05  CONP-REMARKS               PIC X(120).
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-CURRENCY-CODE         PIC X(3).
           05  CONP-STATUS-CODE           PIC X(3).
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-LINE-COUNT            PIC S9(9) COMP.
           05  CONP-FILLER          PIC X(38).
