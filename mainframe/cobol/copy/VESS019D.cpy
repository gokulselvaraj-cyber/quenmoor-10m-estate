      * ==================================================================
      * COPYBOOK : VESS019D - APAC STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS019D.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(12).
           05  VESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESS-PORT-OF-DISCHARGE     PIC X(5).
           05  VESS-PERIL-CODE            PIC X(4).
           05  VESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESS-LINE-COUNT            PIC S9(9) COMP.
           05  VESS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESS-APPROVED-FLAG         PIC X.
           05  VESS-LIEN-FLAG             PIC X.
           05  VESS-FILLER          PIC X(17).
