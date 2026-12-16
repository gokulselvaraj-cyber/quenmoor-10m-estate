      * ==================================================================
      * COPYBOOK : CONP009O - PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP009O.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(10).
           05  CONP-STATUS-CODE           PIC X(3).
           05  CONP-PORT-OF-DISCHARGE     PIC X(5).
           05  CONP-CREATED-BY            PIC X(12).
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-LINE-COUNT            PIC S9(9) COMP.
           05  CONP-FILLER          PIC X(28).
