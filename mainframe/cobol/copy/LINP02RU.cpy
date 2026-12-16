      * ==================================================================
      * COPYBOOK : LINP02RU - NORDIC PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP02RU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(16).
           05  LINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINP-PORT-OF-LOADING       PIC X(5).
           05  LINP-LINE-COUNT            PIC S9(9) COMP.
           05  LINP-LIEN-FLAG             PIC X.
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-CREATED-BY            PIC X(12).
           05  LINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINP-FILLER          PIC X(34).
