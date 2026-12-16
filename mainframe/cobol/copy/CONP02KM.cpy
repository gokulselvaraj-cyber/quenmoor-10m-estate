      * ==================================================================
      * COPYBOOK : CONP02KM - NORDIC PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP02KM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(10).
           05  CONP-LIEN-FLAG             PIC X.
           05  CONP-SETTLEMENT-DATE       PIC 9(8).
           05  CONP-SETTLEMENT-DATE-R REDEFINES CONP-SETTLEMENT-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-EFFECTIVE-DATE        PIC 9(8).
           05  CONP-EFFECTIVE-DATE-R REDEFINES CONP-EFFECTIVE-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-TREATY-REF            PIC X(12).
           05  CONP-LINE-COUNT            PIC S9(9) COMP.
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-FILLER          PIC X(38).
