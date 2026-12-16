      * ==================================================================
      * COPYBOOK : CONP070M - NORDIC1PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP070M.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(10).
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-TREATY-REF            PIC X(12).
           05  CONP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-COUNTRY-CODE          PIC X(2).
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-LIEN-FLAG             PIC X.
           05  CONP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-FILLER          PIC X(38).
