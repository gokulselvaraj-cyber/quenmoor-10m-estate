      * ==================================================================
      * COPYBOOK : CONP03OM - GULF PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP03OM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-APPROVED-FLAG         PIC X.
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-LIEN-FLAG             PIC X.
           05  CONP-PORT-OF-LOADING       PIC X(5).
           05  CONP-TREATY-REF            PIC X(12).
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-QUANTITY              PIC S9(9) COMP.
           05  CONP-FILLER          PIC X(38).
